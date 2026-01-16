//MSVEditor_Asset.h
#pragma once

#include "CoreMinimal.h"
#include "Data/VehicleData.h"	//Header file we are pulling the vehicle data from
#include "MSVEditor_Asset.generated.h"

//Broadcasts when mesh is changed in editor (OnMeshChanged)
DECLARE_MULTICAST_DELEGATE(FOnVehicleMeshChanged);
DECLARE_MULTICAST_DELEGATE(FOnSeatsChanged);

UCLASS(BlueprintType)
class MULTISEATVEHICLESTOOLKITRUNTIME_API UMSVEditor_Asset : public UObject
{
	GENERATED_BODY()
	public:
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vehicle Data")
		//holds vehicle config being edited in this asset
		FVehicleData VehicleData;
		//notifies editor when mesh is changed
		FOnVehicleMeshChanged OnMeshChanged;

		FOnSeatsChanged OnSeatsChanged;

	#if WITH_EDITOR
		// Called when a property changes in the editor (e.g. mesh change)
		virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	#endif

};