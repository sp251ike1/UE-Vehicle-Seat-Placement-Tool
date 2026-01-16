#pragma once

#include "CoreMinimal.h"
#include "AssetTypeActions_Base.h"

class MSV_AssetAction : public FAssetTypeActions_Base
{
	public:
		MSV_AssetAction(EAssetTypeCategories::Type category);

	public:
		virtual FText GetName() const override;
		virtual FColor GetTypeColor() const override;
		virtual UClass* GetSupportedClass() const override;

		virtual void OpenAssetEditor(const TArray<UObject*>& inObjects, TSharedPtr<class IToolkitHost> editWithinLevelEditor = TSharedPtr<IToolkitHost>()) override;
		virtual uint32 GetCategories() override;

	private:
		EAssetTypeCategories::Type _assetCategory;
};