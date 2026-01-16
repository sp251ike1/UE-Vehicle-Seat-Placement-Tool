#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "ChaosVehicleWheel.h"						//wheel class itself
#include "ChaosWheeledVehicleMovementComponent.h"	//where WheelSetups array is
#include "VehicleData.generated.h"					// Required for reflection on USTRUCT

//this data class is used by both the editor asset and the end vehicle data asset
UENUM(BlueprintType)
enum class E_MovementType : uint8
{
	GroundVehicle		UMETA(DisplayName = "Ground Vehicle"),
	Helicopter			UMETA(DisplayName = "Helicopter"),
	Jet					UMETA(DisplayName = "Jet")
};

UENUM(BlueprintType)
enum class E_SeatRole : uint8
{
	Driver				UMETA(DisplayName = "Driver"),
	Gunner				UMETA(DisplayName = "Gunner"),
	DriverGunner		UMETA(DisplayName = "Driver Gunner"),
	Passenger			UMETA(DisplayName = "Passenger")
};

UENUM(BlueprintType)
enum class E_ViewMethod : uint8
{
	Windowed			UMETA(DisplayName = "Windowed"),
	Remote				UMETA(DisplayName = "Remote"),
	Separate			UMETA(DisplayName = "Separate")
};

USTRUCT(BlueprintType)
struct FSeatData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Seat")
	bool isOccupied;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Seat")
	E_SeatRole SeatRole;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Seat")
	E_ViewMethod ViewMethod;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Seat")
	class UInputMappingContext* InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Seat")
	FTransform SeatTransform;

};

//Mirrors the "Wheel Setup" Property of ChaosWheeledVehicleMovement Component
//should somehow be applied to ChaosWheeledVehicleMovement Component
USTRUCT(BlueprintType)
struct FWheelData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UChaosVehicleWheel> WheelClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName BoneName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector AdditionalOffset;
};


USTRUCT(BlueprintType)
struct FVehicleData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vehicle")
	FString Vehicle_Name = TEXT("[UNNAMED]");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vehicle")
	E_MovementType MovementType;

	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "Vehicle")
	TSoftObjectPtr<USkeletalMesh> VehicleMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vehicle")
	TArray <FSeatData> Seats;

	//Wheel data will only show up if the movement type is ground
	UPROPERTY(EditAnywhere, Category = "Ground", meta = (EditCondition = "MovementType == E_MovementType::GroundVehicle", EditConditionHides))
	TArray <FWheelData> WheelData;
};

