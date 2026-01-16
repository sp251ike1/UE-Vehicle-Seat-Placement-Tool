//MSV_Viewport.cpp
#include "MSV_Viewport.h"
#include "Engine/World.h"        // For UWorld::SpawnActor
//#include "GameFramework/Actor"     //for aa actor
#include "Components/SceneComponent.h" // For USceneComponent (root of actor)
#include "MSV_SeatPreviewActor.h"
#include "MSV_ViewportClient.h"

void MSV_Viewport::Construct(const FArguments& InArgs)
{
	//DON'T CREATE PREVIEWSCENE OR VIEWPORTCLIENT HERE

	//build the actual slate widget
	SEditorViewport::Construct(SEditorViewport::FArguments());

    // Register a Slate timer that makes Tick() run every frame
    //RegisterActiveTimer(0.f, FWidgetActiveTimerDelegate::CreateSP(this, &MSV_Viewport::HandleActiveTick));

}

//called from MSV_EditorApp when the mesh changes
void MSV_Viewport::SetVehicleMesh(USkeletalMesh* inMesh)
{
	if (!inMesh || !PreviewScene.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("SetVehicleMesh: Invalid mesh or preview scene."));
		return;
	}

    UWorld* PreviewWorld = PreviewScene->GetWorld();
    if (!PreviewWorld)
    {
        UE_LOG(LogTemp, Error, TEXT("SetVehicleMesh: PreviewWorld is invalid!"));
        return;
    }

    // 1. Clean up previous actor and components
    if (PreviewActor)
    {
        // Destroying the actor will also destroy its owned components
        PreviewActor->Destroy();
        PreviewActor = nullptr;
        PreviewMeshComponent = nullptr; // Reset the component pointer
    }
    // No need to call PreviewScene->RemoveComponent directly if owned by actor being destroyed.

    if (!inMesh) // If the new mesh is null, we just cleaned up, so we're done.
    {
        UE_LOG(LogTemp, Warning, TEXT("SetVehicleMesh: Input mesh is null, cleaned up previous actor."));
        return;
    }

    // 2. Spawn a new transient AActor in the preview world
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    SpawnParams.ObjectFlags |= RF_Transient; // Mark as transient so it's not saved
    PreviewActor = PreviewWorld->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
    PreviewActor->SetActorTickEnabled(true);
    PreviewActor->PrimaryActorTick.bCanEverTick = true;
    PreviewActor->PrimaryActorTick.bStartWithTickEnabled = true;


    if (!PreviewActor)
    {
        UE_LOG(LogTemp, Error, TEXT("SetVehicleMesh: Failed to spawn PreviewActor!"));
        return;
    }
    UE_LOG(LogTemp, Warning, TEXT("SetVehicleMesh: Spawned PreviewActor: %s"), *GetNameSafe(PreviewActor));

    // 3. Create the SkeletalMeshComponent, with the new actor as its outer
    PreviewMeshComponent = NewObject<USkeletalMeshComponent>(PreviewActor, TEXT("PreviewMeshComponent"), RF_Transient);
    if (!PreviewMeshComponent)
    {
        UE_LOG(LogTemp, Error, TEXT("SetVehicleMesh: Failed to create PreviewMeshComponent!"));
        PreviewActor->Destroy(); // Clean up the actor if component creation fails
        PreviewActor = nullptr;
        return;
    }

    // 4. Set the skeletal mesh
    PreviewMeshComponent->SetSkeletalMesh(inMesh);

    // 5. Attach the component to the actor's root (or make it the root)
    // For a simple single mesh, making it the root is common
    PreviewMeshComponent->SetupAttachment(PreviewActor->GetRootComponent());
    PreviewActor->SetRootComponent(PreviewMeshComponent);

    // 6. Register the component with the world. 
    // This is often handled automatically when an actor is spawned and its components are set up correctly.
    // However, explicitly calling it after setup ensures it's fully active.
    PreviewMeshComponent->RegisterComponent();

    // 7. Set visibility (usually true by default, but explicit is good)
    PreviewMeshComponent->SetVisibility(true);
    PreviewMeshComponent->SetHiddenInGame(false);

    // FPreviewScene::AddComponent is typically used for components NOT associated with an Actor in the world.
    // Since PreviewMeshComponent is now part of PreviewActor which is in PreviewWorld (managed by PreviewScene),
    // FPreviewScene will automatically discover and render it. No need for explicit AddComponent here.
    // If you add it here, you might see "Already registered" type logs.
    // PreviewScene->AddComponent(PreviewMeshComponent, FTransform::Identity); // <-- DO NOT DO THIS IF COMPONENT IS ON ACTOR

    UE_LOG(LogTemp, Warning, TEXT("SetVehicleMesh: Mesh set to %s"), *inMesh->GetName());
    UE_LOG(LogTemp, Warning, TEXT("Component registered: %s"), *PreviewMeshComponent->GetFullName());
    UE_LOG(LogTemp, Warning, TEXT("Attached to world: %s"), *PreviewMeshComponent->GetWorld()->GetName());

    // 8. Frame the mesh in the viewport and invalidate for redraw
    if (ViewportClient.IsValid())
    {
        const FBoxSphereBounds Bounds = inMesh->GetBounds();
        ViewportClient->FocusViewportOnBox(Bounds.GetBox(), true);
        ViewportClient->Invalidate(true, true); // Force redraw
    }
    else 
    {
        UE_LOG(LogTemp, Error, TEXT("SetVehicleMesh: ViewportClient is invalid for framing or redraw."));
    }
	
    PreviewActor->SetActorTickEnabled(true);
    PreviewActor->PrimaryActorTick.bCanEverTick = true;

    PreviewActor->Tick(0.016f); // Manual call for test

    UE_LOG(LogTemp, Warning, TEXT("Viewport.cpp, SetVehicleMesh: Test tick called manually on PreviewActor"));

}

void MSV_Viewport::RebuildSeatActors(const TArray<FSeatData>& Seats)
{
    if (!PreviewScene.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("RebuildSeatActors: No valid PreviewScene!"));
        return;
    }

    //wtf is this
    UWorld* World = PreviewScene->GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("RebuildSeatActors: No valid World!"));
        return;
    }

    // Clear old actors <-- we're not deleting all seats if we add are we (this is meant for multipe seats after all)
    for (AMSV_SeatPreviewActor* SeatActor : SeatPreviewActors)
    {
        if (SeatActor)
        {
            SeatActor->Destroy();
        }
    }
    SeatPreviewActors.Empty();

    //spawn new seat actors
    for (int32 i = 0; i < Seats.Num(); ++i)
    {
        FActorSpawnParameters Params;
        Params.ObjectFlags = RF_Transient;

        AMSV_SeatPreviewActor* NewSeat = World->SpawnActor<AMSV_SeatPreviewActor>(Params);
        if (NewSeat)
        {
            NewSeat->AttachToActor(PreviewActor, FAttachmentTransformRules::KeepRelativeTransform);
            NewSeat->Initialize(i, Seats[i]);
            SeatPreviewActors.Add(NewSeat);
            UE_LOG(LogTemp, Warning, TEXT("Viewport.cpp: Spawned seat actor ID: %d at %s"), i, *Seats[i].SeatTransform.GetLocation().ToString());
            NewSeat->SetActorTickEnabled(true);
            UE_LOG(LogTemp, Warning, TEXT("CHECK THIS REGARDING EVENT TICK: Spawned seat %d (Tick enabled = %d)"), i, NewSeat->PrimaryActorTick.IsTickFunctionEnabled());

            // Also force tick enable for sanity
            NewSeat->PrimaryActorTick.bCanEverTick = true;




        }
    }
}

TSharedRef<FEditorViewportClient> MSV_Viewport::MakeEditorViewportClient()
{
    //Create and assign PreviewScene here
    PreviewScene = MakeShared<FPreviewScene>(FPreviewScene::ConstructionValues());

    //use that scene in the viewport client
    ViewportClient = MakeShareable(new FMSV_EditorViewportClient(PreviewScene.Get(), SharedThis(this)));
    ViewportClient->SetViewLocation(FVector(0, -300, 150));
    ViewportClient->SetViewRotation(FRotator(-15.f, 0.f, 0.f));
    ViewportClient->SetViewModes(VMI_Lit, VMI_Lit);
    ViewportClient->SetRealtime(true);
    ViewportClient->bSetListenerPosition = false;
    UE_LOG(LogTemp, Warning, TEXT("MAKEEDITORVIEWPORT CLIENT WAS CALLED HERE HERE"));

    return ViewportClient.ToSharedRef(); // Must return TSharedRef

}

EActiveTimerReturnType MSV_Viewport::HandleActiveTick(double InCurrentTime, float InDeltaTime)
{
    this->Tick(FGeometry(), InCurrentTime, InDeltaTime);
    return EActiveTimerReturnType::Continue;
}


