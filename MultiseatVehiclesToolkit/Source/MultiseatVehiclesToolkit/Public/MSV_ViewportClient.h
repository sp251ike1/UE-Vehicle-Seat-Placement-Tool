//MSV_ViewportClient.h
#pragma once

#include "CoreMinimal.h"
#include "EditorViewportClient.h"    //gives us FLevelEditorViewportClient/Editor Mode tools (all the benefits of EditorViewportClient + Editor Mode tools (transform gizmo)
#include "SEditorViewport.h"
#include "EditorGizmos/EditorTransformGizmo.h"
#include "EditorGizmos/EditorTransformProxy.h"
#include "EditorGizmos/EditorTransformGizmoUtil.h"
#include "Components/WidgetComponent.h"
#include "EditorModeManager.h"
#include "EdModeInteractiveToolsContext.h"

#include "MSV_SeatPreviewActor.h"

class FMSV_EditorViewportClient : public FEditorViewportClient
{
public:
    //constructor
    FMSV_EditorViewportClient(FPreviewScene* InPreviewScene, const TSharedRef<SEditorViewport>& InEditorViewport);
    //handles input events
    virtual bool InputKey(const FInputKeyEventArgs& EventArgs) override;
    //virtual void Draw(const FSceneView* View, FPrimitiveDrawInterface* PDI) override;
    
    virtual void OnEditorSelectionChanged(UObject* Object);

    //override to enable transform widget
    virtual bool UsesTransformWidget() const;

    //override to specify transform widget location
    virtual FVector GetWidgetLocation() const override;

    //override to update per-frame logic
    virtual void Tick(float DeltaTime) override;

    //allows widget rendering (if true)
    virtual bool ShouldDrawWidget() const;

    //widget mode (translate, rotate, scale, etc)
    virtual UE::Widget::EWidgetMode GetWidgetMode() const override;

    //world vs local coordinate space
    virtual ECoordSystem GetWidgetCoordSystemSpace() const override;

protected:
    void ProcessClick(FViewport* InViewport, int32 MouseX, int32 MouseY);

private: 
    //tools context to manage gizmos/tools
    //https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Editor/EditorInteractiveToolsFramework/UEditorInteractiveToolsContext
    UEditorInteractiveToolsContext* ToolsContext = nullptr;
    //the gizmo itself
    UTransformGizmo* TransformGizmo = nullptr;
    //holds current selection transform data
    UTransformProxy* TransformProxy = nullptr;

    //the seat we have selected in the viewport
    //there is no seat selected by default, so this defaults to null
    AMSV_SeatPreviewActor* SelectedSeat = nullptr;

    //current transform gizmo mode (translate, rotate, scale, etc)
    UE::Widget::EWidgetMode WidgetMode = UE::Widget::WM_Translate;
};
