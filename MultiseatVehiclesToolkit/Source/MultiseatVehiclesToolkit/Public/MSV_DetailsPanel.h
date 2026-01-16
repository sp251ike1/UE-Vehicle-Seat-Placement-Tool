//MSV_Details.h
#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "MSVEditor_Asset.h"

class IDetailsView;

/**
 * A custom UI widget that wraps a DetailsView for editing vehicle data.
 * Later, we can add buttons and extra controls here.
 */

class MSV_DetailsPanel : public SCompoundWidget
{
	public:
		SLATE_BEGIN_ARGS(MSV_DetailsPanel) {}
		// The asset to edit; passed in from the editor app
		SLATE_ARGUMENT(TWeakObjectPtr<UMSVEditor_Asset>, EditorAsset)
		SLATE_END_ARGS()

		//build the widget
		void Construct(const FArguments& InArgs);

	private:
		// Weak ref to the editor asset CONTAINING vehicle data
		TWeakObjectPtr<UMSVEditor_Asset> EditorAsset;

		// The actual UE5 property editor widget
		TSharedPtr<IDetailsView> DetailsView;

		// Handle export button click
		FReply OnExportToDataAssetClicked();
};
