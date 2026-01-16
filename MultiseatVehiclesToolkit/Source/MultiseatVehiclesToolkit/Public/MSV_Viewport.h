//MSV_Viewport.h
#pragma once

#include "CoreMinimal.h"
#include "SEditorViewport.h"	//https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Editor/UnrealEd/SEditorViewport?application_version=5.3
#include "Widgets/SCompoundWidget.h"
#include "EditorViewportClient.h"
//#include "SkeletalMeshComponent.h" // Make sure this is included
#include "Engine/SkeletalMesh.h" // For USkeletalMesh
#include "Data/VehicleData.h"
#include "MSV_SeatPreviewActor.h"

//#include "EditorViewportClient.h"
//#include "PreviewScene.h"


class MSV_Viewport : public SEditorViewport		//subclass of SEditorViewport 
{
	public:
		SLATE_BEGIN_ARGS(MSV_Viewport) {}
		SLATE_END_ARGS()

		//construct the viewport widget
		//call during SNEW(...) CONSTRUCTION
		void Construct(const FArguments& InArgs);
		//virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
		virtual bool SupportsKeyboardFocus() const override { return true; }



		//called from MSV_EditorApp when the mesh changes
		//sets and updates the mesh shown in the preview scene
		void SetVehicleMesh(USkeletalMesh* inMesh);
		
		void RebuildSeatActors(const TArray<FSeatData>& Seats);

	protected:

		//https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Editor/UnrealEd/SEditorViewport?application_version=5.3
		//virtual TSharedRef<SEditorViewport> GetViewportWidget() override;	//<-- this function doesn't exist in SEditorViewport
		//returns the viewport client used to control camera, view modes, etc
		virtual TSharedRef<FEditorViewportClient> MakeEditorViewportClient() override;
		//bind editor viewport commands (optional: like orbit, F-focus, etc)
		virtual void BindCommands() override {}

	private:
		//manages rendering and camera logic
		TSharedPtr<FEditorViewportClient> ViewportClient;
		//preview scene that holds components like the mesh
		TSharedPtr<FPreviewScene> PreviewScene;
		//the vehicle/skeletal mesh/visual component we update

		EActiveTimerReturnType HandleActiveTick(double InCurrentTime, float InDeltaTime);



		UPROPERTY()
		USkeletalMeshComponent* PreviewMeshComponent;

		// This is the CRITICAL ADDITION: An AActor to host your SkeletalMeshComponent
		UPROPERTY()
		AActor* PreviewActor;

		UPROPERTY()
		TArray<AMSV_SeatPreviewActor*> SeatPreviewActors;	// * = pointer instead of a full copy

};