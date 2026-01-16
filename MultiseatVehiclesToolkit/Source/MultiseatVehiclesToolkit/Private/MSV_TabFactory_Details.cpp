//MSV_TabFactory_Details.cpp
#include "MSV_TabFactory_Details.h"
#include "MSV_EditorApp.h"
#include "MSV_DetailsPanel.h"

#define LOCTEXT_NAMESPACE "MSVEditorDetails"

MSV_TabFactory_Details::MSV_TabFactory_Details(TSharedPtr<class MSV_EditorApp> app) : FWorkflowTabFactory(FName("DetailsTab"), app)
//-------TAB IDENTIFIER = "DetailsTab"----------------------//
{
	App = app;		//store it so CreateTabBody can use it
	TabLabel = LOCTEXT("PropertiesTab", "Vehicle Details");
	ViewMenuDescription = LOCTEXT("PropertiesTabDescription", "Vehicle Details");
	ViewMenuTooltip = LOCTEXT("Tooltip", "Vehicle Details");
}

TSharedRef<SWidget> MSV_TabFactory_Details::CreateTabBody(const FWorkflowTabSpawnInfo& info) const
{
	UE_LOG(LogTemp, Warning, TEXT("MSV_TabFactory_Details::CreateTabBody called"));

	//App.Pin = accesses the editor application to get the asset
	TSharedPtr<MSV_EditorApp> AppPtr = App.Pin();
	if (!AppPtr.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("CreateTabBody: App is invalid!"));
		return SNew(STextBlock).Text(FText::FromString("Failed to load details view."));
	}

	// Pass the currently edited asset into the custom details panel
	//Calls the SLATE_ARGUMENT property setter(the.EditorAsset() part)
	return SNew(MSV_DetailsPanel).EditorAsset(AppPtr->GetWorkingAsset());
	UE_LOG(LogTemp, Error, TEXT("App.IsValid() = %d"), App.IsValid());
	//UE_LOG(LogTemp, Error, TEXT("App.Pin()->GetName() = %s"), *App.Pin()->GetName());

}

FText MSV_TabFactory_Details::GetTabToolTipText(const FWorkflowTabSpawnInfo& info) const
{
	return LOCTEXT("DetailsTooltip", "Edit the vehicle data and settings.");
}
