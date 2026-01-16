#include "MSV_Factory.h"
#include "MSVEditor_Asset.h"

//this is used when creating a new MSV asset
UMSV_Factory::UMSV_Factory(const FObjectInitializer& objectInitializer) : Super(objectInitializer)
{
	SupportedClass = UMSVEditor_Asset::StaticClass();
}

UObject* UMSV_Factory::FactoryCreateNew(UClass* uclass, UObject* inParent, FName name, EObjectFlags flags, UObject* context, FFeedbackContext* warn)
{
	UMSVEditor_Asset* createdasset = NewObject<UMSVEditor_Asset>(inParent, uclass, name, flags);
	return createdasset;
}

bool UMSV_Factory::CanCreateNew() const
{
	return true;
}