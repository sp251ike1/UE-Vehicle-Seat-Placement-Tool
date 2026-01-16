#include "MSV_AssetAction.h"
#include "MSVEditor_Asset.h"
#include "MSV_EditorApp.h"

MSV_AssetAction::MSV_AssetAction(EAssetTypeCategories::Type category)
{
	_assetCategory = category;	//assign asset category
}

FText MSV_AssetAction::GetName() const
{
	return NSLOCTEXT("AssetTypeActions", "AssetTypeActions_VehicleEditor", "VehicleEditor");
}

FColor MSV_AssetAction::GetTypeColor() const
{
	return FColor::Red;
}

UClass* MSV_AssetAction::GetSupportedClass() const
{
	return UMSVEditor_Asset::StaticClass();
}

void MSV_AssetAction::OpenAssetEditor(const TArray<UObject*>& inObjects, TSharedPtr<class IToolkitHost> EditHost)
{
	// Decide editor mode: standalone window or docked into main editor
	EToolkitMode::Type Mode = EditHost.IsValid() ? EToolkitMode::WorldCentric : EToolkitMode::Standalone;

	for (UObject* Object : inObjects)
	{
		//see if its msv editor asset
		if (UMSVEditor_Asset* EditorAsset = Cast<UMSVEditor_Asset>(Object))
		{
			//create the editor window/toolkit
			TSharedRef<MSV_EditorApp> EditorToolkit = MakeShared<MSV_EditorApp>();
			//launch the editor
			EditorToolkit->InitMSVEditor(Mode, EditHost, EditorAsset);
		}
	}
}

uint32 MSV_AssetAction::GetCategories()
{
	return _assetCategory;
}