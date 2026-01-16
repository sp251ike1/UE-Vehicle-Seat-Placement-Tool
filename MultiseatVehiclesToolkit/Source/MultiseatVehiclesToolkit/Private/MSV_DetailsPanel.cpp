//MSV_DetailsPanel.cpp
#include "MSV_DetailsPanel.h"
#include "MSVEditor_Asset.h"
#include "IDetailsView.h"
#include "PropertyEditorModule.h"
#include "Modules/ModuleManager.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Editor.h"

void MSV_DetailsPanel::Construct(const FArguments& InArgs)
{
	EditorAsset = InArgs._EditorAsset;
	FPropertyEditorModule& PropertyEditor = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	//set up the details view
	FDetailsViewArgs Args;
	Args.bHideSelectionTip = true;
	Args.bLockable = false;
	Args.bSearchInitialKeyFocus = true;
	Args.bUpdatesFromSelection = false;

	DetailsView = PropertyEditor.CreateDetailView(Args);

	if (EditorAsset.IsValid())
	{
		DetailsView->SetObject(EditorAsset.Get());
	}

	//Build the UI layout
	ChildSlot
		[
			SNew(SVerticalBox)

				//Export Button
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SNew(SButton)
						.Text(FText::FromString("Export to Data Asset"))
						.OnClicked(this, &MSV_DetailsPanel::OnExportToDataAssetClicked)
				]

				//Details Panel
				+ SVerticalBox::Slot()
				.FillHeight(1.0f)
				.Padding(4)
				[
					DetailsView.ToSharedRef()
				]

		];
	UE_LOG(LogTemp, Warning, TEXT("DetailsTab factory registered!"));

}

FReply MSV_DetailsPanel::OnExportToDataAssetClicked()
{
	if (!EditorAsset.IsValid())
	{
		return FReply::Handled();
	}

	//Replace this with actual export logic later
	UE_LOG(LogTemp, Warning, TEXT("Exporting to data asset not implemented yet!"));

	return FReply::Handled();
}

