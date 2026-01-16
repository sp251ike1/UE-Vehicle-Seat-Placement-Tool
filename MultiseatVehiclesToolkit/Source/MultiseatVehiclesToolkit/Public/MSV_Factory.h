#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "MSV_Factory.generated.h"

//used when creating a new MSV asset
//NOT USED when opening a pre-existing MSV asset
UCLASS()
class UMSV_Factory : public UFactory
{
	GENERATED_BODY()
	
	public:
		UMSV_Factory(const FObjectInitializer& objectInitializer);

		//core function that creates new asset when user clicks "Add New --> Custom Asset" in content menu
		virtual UObject* FactoryCreateNew(UClass* uclass, UObject* inParent, FName name, EObjectFlags flags, UObject* context, FFeedbackContext* warn);
		virtual bool CanCreateNew() const override;
};