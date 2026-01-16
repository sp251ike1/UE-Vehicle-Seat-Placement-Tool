//MSV_ViewportClient.cpp
#include "MSV_ViewportClient.h"
#include "Editor.h"
#include "Engine/Selection.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "HitProxies.h"
#include "EngineUtils.h"        //HActor defined here
#include "EditorModeManager.h"
#include "EditorGizmos/EditorTransformGizmoUtil.h"
#include "EditorGizmos/EditorTransformGizmo.h"
#include "EditorGizmos/TransformGizmo.h"
#include "MSV_TransformGizmo.h"
#include "MSV_SeatPreviewActor.h"

//constructor
FMSV_EditorViewportClient::FMSV_EditorViewportClient(FPreviewScene* InPreviewScene, const TSharedRef<SEditorViewport>& InEditorViewport) : FEditorViewportClient(nullptr, InPreviewScene, InEditorViewport)
{
    //make the viewport update in realtime
    SetRealtime(true);
    bSetListenerPosition = false;
    //set default view modes (lit/shaded)
    SetViewModes(VMI_Lit, VMI_Lit);
    //set initial camera location and rotation in preview scene
    SetViewLocation(FVector(0, -300, 150));
    SetViewRotation(FRotator(-15.f, 0.f, 0.f));

    //enable default transform widget drawing
    bShowWidget = false;

    //set default gizmo mode (translate)
    WidgetMode = UE::Widget::EWidgetMode::WM_Translate;

    //create new interactive tools context object and initialize with mode manager
    //manages gizmos, transactions, input routing
    //ToolsContext = NewObject<UEditorInteractiveToolsContext>();
    // Initialize the tools context with the global editor mode tools singleton
    // This mirrors how Level Editor and asset editors integrate with the mode tools
    //ToolsContext->InitializeContextWithEditorModeManager(&GLevelEditorModeTools());

    //use global tools context managed by the editor
    ToolsContext = GLevelEditorModeTools().GetInteractiveToolsContext();

    if (!ToolsContext)
    {
        UE_LOG(LogTemp, Error, TEXT("MSV_VIEWPORTCLIENT: ToolsContext is NULL! Cannot initialize gizmo support."));
        return;
    }

    if (!ToolsContext->ToolManager)
    {
        UE_LOG(LogTemp, Error, TEXT("MSV_VIEWPORTCLIENT: ToolManager is NULL after initialization"));
        return;
    }


    //register transform gizmo context object so the context can spawn gizmos correctly
    UE::EditorTransformGizmoUtil::RegisterTransformGizmoContextObject(&GLevelEditorModeTools());

    if (!ToolsContext || !ToolsContext->ToolManager)
    {
        UE_LOG(LogTemp, Error, TEXT("ToolsContext or ToolManager is NULL!"));
        return;  // or handle error
    }

    // Create default transform gizmo and proxy (does all internal setup properly)
    // This replaces manual creation + calling protected SetActiveTarget
    TransformGizmo = UE::EditorTransformGizmoUtil::GetDefaultTransformGizmo(ToolsContext->ToolManager);
    if (TransformGizmo && TransformGizmo->IsValidLowLevel())
    {
        UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Constructor: TransformGizmo created: %s"), *TransformGizmo->GetName());
        TransformGizmo->ClearActiveTarget();
        TransformGizmo->SetVisibility(false);
        UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Constructor: TransformGizmo created: %s"), *TransformGizmo->GetName());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("MSV_VIEWPORTCLIENT: TransformGizmo is NULL"));
        //TransformGizmo->ClearActiveTarget();
    }

    //create an empty transform proxy which will be updated when user selects something
    TransformProxy = NewObject<UTransformProxy>();
    if (!TransformProxy || !TransformProxy->IsValidLowLevel())
    {
        UE_LOG(LogTemp, Error, TEXT("MSV_VIEWPORTCLIENT: Failed to create a valid TransformProxy"));
    }

    //attach proxy to gizmo initially (so it exists even before selection)
    GEditor->GetSelectedActors()->SelectObjectEvent.AddRaw(this, &FMSV_EditorViewportClient::OnEditorSelectionChanged);

    UE_LOG(LogTemp, Warning, TEXT("[MSV_ViewportClient] Constructed and configured."));
    UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Initial selected actors count: %d"), GEditor->GetSelectedActors()->Num());

//if (TransformGizmo)
  //  {
    //    TransformGizmo->SetActiveTarget(nullptr);
    //}
    SelectedSeat = nullptr;
 
    OnEditorSelectionChanged(nullptr);
}

void FMSV_EditorViewportClient::OnEditorSelectionChanged(UObject* Object)
{
    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged fired"));

    SelectedSeat = nullptr;

    //clear gizmo active target BEFORE replacing TransformProxy
    if (TransformGizmo)
    {
        TransformGizmo->ClearActiveTarget();
        TransformGizmo->SetVisibility(false);
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged TransformGizmo1 created: %s"), * TransformGizmo->GetName());
    }

    //clears previous transform proxy, discard the old to clear previous targets
    TransformProxy = NewObject<UTransformProxy>();
    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged TransformProxy1: %s"), *TransformProxy->GetName());

    //iterate over selected actors and add their root components to the transform proxy
    // Needed because the gizmo needs a target proxy with one or more components to manipulate
    for (FSelectionIterator It(*GEditor->GetSelectedActors()); It; ++It)
    {
        AMSV_SeatPreviewActor* SelectedActor = Cast<AMSV_SeatPreviewActor>(*It);
        UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged, ENTERLOOP"));
        UE_LOG(LogTemp, Warning, TEXT("Selected actor at startup: %s"), SelectedActor ? *SelectedActor->GetName() : TEXT("nullptr"));

        if (SelectedActor && SelectedActor->GetRootComponent())
        {
            USceneComponent* RootComp = SelectedActor->GetRootComponent();
            RootComp->SetMobility(EComponentMobility::Movable);
            SelectedSeat = SelectedActor;
            TransformProxy->AddComponent(RootComp);
            UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Added root component to proxy: %s"), *RootComp->GetName());
            UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Component is registered: %s"), RootComp->IsRegistered() ? TEXT("true") : TEXT("false"));
            UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Component world: %s"), *RootComp->GetWorld()->GetName());
            UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: Added root component to TransformProxy: %s"), *SelectedActor->GetRootComponent()->GetName());
            UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged, in for loop: %s"), *SelectedSeat->GetName());
            UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged, in for loop: %s"), *SelectedActor->GetName());
            break; //only support 1 seat selected at a time
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: Selected actor has no root component"));
        }
    }

    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged, finished for loop"));



    // Set the active target of the transform gizmo to the newly created proxy
    // This makes the gizmo appear and control the selected actor(s)
    //only activate gizmo if valid seat is selected
    if (SelectedSeat && TransformGizmo && TransformProxy)
    {
        TransformGizmo->SetActiveTarget(TransformProxy);
        //TransformGizmo->ReinitializeGizmoTransform(FTransform(SelectedSeat->GetActorLocation()));
        TransformGizmo->SetVisibility(true);
        bShowWidget = true;
        UE_LOG(LogTemp, Log, TEXT("Gizmo activated for seat: %s"), *SelectedSeat->GetName());
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged TransformGizmo2: %s"), *TransformGizmo->GetName());
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged TransformProxy2: %s"), *TransformProxy->GetName());
    }
    else if (TransformGizmo)
    {
        //no seat selected, clear gizmo
        TransformGizmo->ClearActiveTarget();
        TransformGizmo->SetVisibility(false);
        bShowWidget = false;
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: OnEditorSelectionChanged TransformGizmo3: %s"), *TransformGizmo->GetName());
        UE_LOG(LogTemp, Log, TEXT("No valid seat selected, get rid of gizmo"));
    }
}

bool FMSV_EditorViewportClient::UsesTransformWidget() const
{
    return true;    //enables transfrom gizmo display
}

//where to put the transform gizmo widget
FVector FMSV_EditorViewportClient::GetWidgetLocation() const
{
    if (SelectedSeat && SelectedSeat->GetRootComponent())
    {
        return SelectedSeat->GetRootComponent()->GetComponentLocation();
    }
    return FVector::ZeroVector;
    

}

void FMSV_EditorViewportClient::Tick(float DeltaTime)
{
    //tick base class
    FEditorViewportClient::Tick(DeltaTime);

    //tick the tools context (needed for gizmo & tool updates)
    if (ToolsContext)
    {
        ToolsContext->Tick(this, DeltaTime);
    }

    //clear gizmo if the selction became invalid
    if (!SelectedSeat || !GEditor->GetSelectedActors()->IsSelected(SelectedSeat))
    {
        if (TransformGizmo)
        {
            TransformGizmo->ClearActiveTarget();
            TransformGizmo->SetVisibility(false);
            //UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: Tick TransformGizmo1: %s"), *TransformGizmo->GetName());
        }
        SelectedSeat = nullptr;
        bShowWidget = false;
    }
    //UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLINET: Tick: ShouldDrawWidget=%s, WidgetMode=%d"), ShouldDrawWidget() ? TEXT("true") : TEXT("false"), (int32)GetWidgetMode());
    Invalidate();


}

bool FMSV_EditorViewportClient::ShouldDrawWidget() const
{
    const bool bShouldDraw = (SelectedSeat != nullptr);
    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: [ShouldDrawWidget] Returning: %s"), bShouldDraw ? TEXT("true") : TEXT("false"));
    UE_LOG(LogTemp, Warning, TEXT("MSV_VIEWPORTCLIENT: [ShouldDrawWidget] SelectedSeat = %s, returning: %s"), SelectedSeat ? *SelectedSeat->GetName() : TEXT("nullptr"), bShouldDraw ? TEXT("true") : TEXT("false"));
    //ensures widget visibility check passes
    return bShouldDraw;
}

UE::Widget::EWidgetMode FMSV_EditorViewportClient::GetWidgetMode() const
{
    //ensures correct gizmo mode
    return WidgetMode;
}

ECoordSystem FMSV_EditorViewportClient::GetWidgetCoordSystemSpace() const
{
    return COORD_World;
}

//handles input events from viewport
bool FMSV_EditorViewportClient::InputKey(const FInputKeyEventArgs& EventArgs)
{

    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: InputKey fired"));
    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: EventArgs.Key: %s, EventArgs.Event: %d"), *EventArgs.Key.GetFName().ToString(), (int32)EventArgs.Event);

    //handle left mouse click ourselves
    if (EventArgs.Key == EKeys::LeftMouseButton && EventArgs.Event == IE_Pressed)
    {


        UE_LOG(LogTemp, Log, TEXT("if 2"));

        //get mouse cursor position in viewport
        const int32 MouseX = Viewport->GetMouseX();
        const int32 MouseY = Viewport->GetMouseY();

        //process the click to select the actor under cursor
        ProcessClick(Viewport, MouseX, MouseY);

        //return true;    //handled the input
    }

    // (rest of code allows base class + tool systems to process input - useful for other interactions/gizmo use)
    if (ToolsContext && ToolsContext->InputRouter)
    {
        bool bHasCaptureBefore = ToolsContext->InputRouter->HasActiveMouseCapture();
        UE_LOG(LogTemp, Log, TEXT("HasActiveInputCapture BEFORE base: %s"), bHasCaptureBefore ? TEXT("true") : TEXT("false"));
    }

    bool bHandled = FEditorViewportClient::InputKey(EventArgs);
    UE_LOG(LogTemp, Log, TEXT("FEditorViewportClient::InputKey returned: %s"), bHandled ? TEXT("true") : TEXT("false"));

    if (ToolsContext && ToolsContext->InputRouter)
    {
        bool bHasCaptureAfter = ToolsContext->InputRouter->HasActiveMouseCapture();
        UE_LOG(LogTemp, Log, TEXT("HasActiveInputCapture AFTER base: %s"), bHasCaptureAfter ? TEXT("true") : TEXT("false"));
    }
   // bool bHandled = FEditorViewportClient::InputKey(EventArgs);
    return bHandled;

}


//called when user clicks in viewport
void FMSV_EditorViewportClient::ProcessClick(FViewport* InViewport, int32 MouseX, int32 MouseY)
{
    UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: ProcessClick fired"));

    //get the hit proxy at the clicked pixel location under mouse
    HHitProxy* HitProxy = InViewport->GetHitProxy(MouseX, MouseY);

    //check if the hit proxy is valid and is an actor proxy (hit an actor)
    if (HitProxy && HitProxy->IsA(HActor::StaticGetType()))
    {
        //cast the hit proxy to an actor proxy to access the actor
        HActor* ActorProxy = static_cast<HActor*>(HitProxy);

        //get the clicked actor from the proxy
        AActor* ClickedActor = ActorProxy->Actor;
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: HitProxy an actor"));

        //check if the actor is valid
        if (ClickedActor)
        {
            //use geditor to select the clicked actor
            GEditor->SelectActor(ClickedActor, true, true);
            UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: Selected actor: %s"), *ClickedActor->GetName());

            //SelectedSeat = Cast<AMSV_SeatPreviewActor>(ClickedActor);
        }
    }
    else
    {
        //clear selection if nothing clicked
        GEditor->SelectNone(true, true);
        UE_LOG(LogTemp, Log, TEXT("no actor clicked, cleared selection"));

        //create empty proxy and detach from gizmo to hide it
        TransformProxy = NewObject<UTransformProxy>();
        UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: ProcessClick: TransformProxy1: %s"), *TransformGizmo->GetName());
        if (TransformGizmo)
        {
            TransformGizmo->ClearActiveTarget();
            TransformGizmo->SetVisibility(false);
            UE_LOG(LogTemp, Log, TEXT("MSV_VIEWPORTCLIENT: ProcessClick: TransformGizmo1: %s"), *TransformGizmo->GetName());
        }
        bShowWidget = false;
    }

}
