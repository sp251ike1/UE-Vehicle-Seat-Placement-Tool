//MSV_EditorApp.h
#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowCentricApplication.h"
#include "MSVEditor_Asset.h"
//#include "MSV_TabFactory_Viewport.h"
#include "MSV_Viewport.h"

class MSV_EditorApp : public FWorkflowCentricApplication, public FEditorUndoClient, public FNotifyHook
{
	public:
		//register tab spawners with editor tab system (viewport, properties, etc)
		virtual void RegisterTabSpawners(const TSharedRef<class FTabManager>& TabManager) override;

		//called by Asset Action to launcher & begin editing asset
		void InitMSVEditor(const EToolkitMode::Type mode, const TSharedPtr<class IToolkitHost>& initToolkitHost, UObject* inObject);

		//manually called after editor is initialized
		virtual void PostInitAssetEditor() override;

		class UMSVEditor_Asset* GetWorkingAsset()
		{
			return AssetToEdit;
		}

		//setter for viewport widget
		void SetViewportWidget(TSharedPtr<MSV_Viewport> InViewportWidget)
		{
			ViewportWidget = InViewportWidget;
		}

	public:
// Required overrides
		virtual FName GetToolkitFName() const override
		{
			return FName(TEXT("MSV_Editor"));
		}

		virtual FText GetBaseToolkitName() const override
		{
			return FText::FromString(TEXT("MSV_Editor"));
		}

		virtual FString GetWorldCentricTabPrefix() const override
		{
			return TEXT("MSV_Editor");
		}

		virtual FLinearColor GetWorldCentricTabColorScale() const override
		{
			return FLinearColor(0.3, 0.2f, 0.15f, 0.5f);
		}

		//ref to tab factory to build the viewport tab
		TSharedPtr<class MSV_TabFactory_Viewport> ViewportTabFactory;
		//ref to live seditorviewport instance (so we can call set vehicle mesh)
		TSharedPtr<class MSV_Viewport> ViewportWidget;

		TSharedPtr<class MSV_TabFactory_Details> DetailsTabFactory;
		//TSharedPtr<class MSV_Details> DetailsWidget;

	private:
		//define editing asset
		UPROPERTY()
		class UMSVEditor_Asset* AssetToEdit = nullptr;

		bool bIsDelegateBound = false;

};