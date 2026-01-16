// Copyright Epic Games, Inc. All Rights Reserved.

#include "MultiseatVehiclesToolkit.h"
#include "MSV_AssetAction.h"
#include "IAssetTools.h"
#include "AssetToolsModule.h"

#define LOCTEXT_NAMESPACE "FMultiseatVehiclesToolkitModule"

void FMultiseatVehiclesToolkitModule::StartupModule()
{
	UE_LOG(LogTemp, Warning, TEXT("Editor module successfully loaded."));

	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	IAssetTools& assetToolsModule = IAssetTools::Get();
	EAssetTypeCategories::Type assetType = assetToolsModule.RegisterAdvancedAssetCategory
	(
		//internal name
		FName(TEXT("MSV")),
		//THE VISIBLE NAME
		//Multi-Seat Vehicles = what will show up in the content browser's right click menu
		LOCTEXT("CustomAssetCategory", "Multi-Seat Vehicles")
	);

	//make instance of CustomAssetAction
	TSharedPtr<MSV_AssetAction> MSV_AssetAction_Instance = MakeShareable(new MSV_AssetAction(assetType));
	//register the AssetTypeAction
	assetToolsModule.RegisterAssetTypeActions(MSV_AssetAction_Instance.ToSharedRef());
}

void FMultiseatVehiclesToolkitModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FMultiseatVehiclesToolkitModule, MultiseatVehiclesToolkit)