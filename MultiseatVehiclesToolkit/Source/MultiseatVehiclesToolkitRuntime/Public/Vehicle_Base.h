// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Data/VehicleDataAsset.h"
#include "Vehicle_Base.generated.h"

UCLASS()
class MULTISEATVEHICLESTOOLKITRUNTIME_API AVehicle_Base : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AVehicle_Base();

	UFUNCTION(BlueprintCallable)
	void ApplyVehicleData();

	UFUNCTION(BlueprintCallable)
	void SetupGroundVehicle();

	UFUNCTION(BlueprintCallable)
	void HandleChaosMovement(bool turnon);

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	USkeletalMeshComponent* VehicleMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UChaosWheeledVehicleMovementComponent* ChaosVehicleMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Default", meta = (ExposeOnSpawn = "true"))
	UVehicleDataAsset* VehicleData;

private:
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void OnConstruction(const FTransform& Transform) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
