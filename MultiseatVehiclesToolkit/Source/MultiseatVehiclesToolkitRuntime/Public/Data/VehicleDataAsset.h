// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/VehicleData.h"	//Header file we are pulling the data from
#include "VehicleDataAsset.generated.h" 

/**
 *A Data Asset wrapper for vehicle data
 * the interface between the data and UE editor
 */

UCLASS(BlueprintType)
class MULTISEATVEHICLESTOOLKITRUNTIME_API UVehicleDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vehicle Data")
	FVehicleData VehicleData;

};
