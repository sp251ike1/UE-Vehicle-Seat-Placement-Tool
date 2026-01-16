// Fill out your copyright notice in the Description page of Project Settings.


#include "Vehicle_Base.h"

// Sets default values
//the constructor definition for the AMyPawn class — 
// it’s where you set up the initial state of your actor(like adding components, setting defaults, etc.).
AVehicle_Base::AVehicle_Base()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//create skeletalmeshcomponent and set it as the root
	VehicleMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VehicleMeshComponent"));				// Create the skeletal Mesh Component
	// Attach the mesh component to the root of the actor (or another component if you prefer)
	RootComponent = VehicleMeshComponent;	

	//
	ChaosVehicleMovement = CreateDefaultSubobject<UChaosWheeledVehicleMovementComponent>(TEXT("ChaosWheeledVehicleMovementComponent"));


}

// Called when the game starts or when spawned
void AVehicle_Base::BeginPlay()
{
	Super::BeginPlay();
	ApplyVehicleData();
	
}

// Called every frame
void AVehicle_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("VehicleData Mesh: %s"), *VehicleData->VehicleData.VehicleMesh.ToString()));
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, FString::Printf(TEXT("VehicleMeshComponent Mesh: %s"), *VehicleMeshComponent->SkeletalMesh->GetName()));

}

void AVehicle_Base::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UE_LOG(LogTemp, Warning, TEXT("OnConstruction called"));
	//ApplyVehicleData();

	
}

// Called to bind functionality to input
void AVehicle_Base::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AVehicle_Base::ApplyVehicleData()
{
	//VehicleMeshComponent->SetSkeletalMesh(VehicleData->VehicleData.VehicleMesh.LoadSynchronous);
	if (VehicleData)		//if VehicleData is valid
	{
		//gets soft reference to USkeletalMesh asset from VehicleData
		//soft reference means we are pointing to it but not loading it into memory
		//instead of storing the ref directly, we are storing pointer that knows where to find it
		//the mesh exists somewhere else, soft ref is holding a path to it
		TSoftObjectPtr<USkeletalMesh> SoftMesh = VehicleData->VehicleData.VehicleMesh;
		//calling LoadSynchronous on the soft ref (SoftMesh)
		//returns a pointer to the loaded USkeletalMesh
		//store that result in LoadedMesh which is now a regular USkeletalMesh ready to use
		USkeletalMesh* LoadedMesh = SoftMesh.LoadSynchronous();

		if (LoadedMesh)
		{
			VehicleMeshComponent->SetSkeletalMesh(LoadedMesh);
			VehicleMeshComponent->SetSimulatePhysics(true);
			VehicleMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			VehicleMeshComponent->SetCollisionObjectType(ECollisionChannel::ECC_Vehicle);
			VehicleMeshComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);

		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to load skeletal mesh from vehicle data asset."));
		}

		E_MovementType MovementType = VehicleData->VehicleData.MovementType;

		switch (MovementType)
		{
			case E_MovementType::GroundVehicle:
				UE_LOG(LogTemp, Log, TEXT("GROUND VEHICLE 111111111111111"));
				SetupGroundVehicle();
				break;
			case E_MovementType::Helicopter:
				UE_LOG(LogTemp, Log, TEXT("Helicopter"));
				HandleChaosMovement(false);
		}
	}
}

void AVehicle_Base::SetupGroundVehicle()
{
	//turn Chaos Wheeled Vehicle Movement on
	HandleChaosMovement(true);
	//setup/implement each wheel from data asset onto vehicle's chaos component
	TArray <FWheelData>& WheelData = VehicleData->VehicleData.WheelData;
	if (ChaosVehicleMovement && WheelData.Num() > 0)	//if ChaosVehicleMovemet is valid AND # of items in WheelData > 0
	{
		//ChaosVehicleMovement->WheelSetups --> accesses WheelSetups array on ChaosMovementComponents (holds WheelSetup structs)
		//.SetNum(WheelData.Num()) --> resizes the WheelSetups array to the # of wheels in WheelData
		ChaosVehicleMovement->WheelSetups.SetNum(WheelData.Num());

		for (int32 i = 0; i < WheelData.Num(); i++)
		{ 
			const FWheelData& SourceData = WheelData[i];
			FChaosWheelSetup& Setup = ChaosVehicleMovement->WheelSetups[i];
			Setup.WheelClass = SourceData.WheelClass;
			Setup.BoneName = SourceData.BoneName;
			Setup.AdditionalOffset = SourceData.AdditionalOffset;

			UE_LOG(LogTemp, Log, TEXT("WHEELS ON THE BUS"));
		}
	}
	//allows the vehicle/chaos vehicle to actual simulate physics properly
	//VERY HEAVY AND RISKY, BUT WE'RE USING IT FOR NOW. WOULD NOT RECOMMEND (ACCORDING TO CHATGPT)
	ChaosVehicleMovement->RecreatePhysicsState(); 
	UE_LOG(LogTemp, Warning, TEXT("SetupGroundVehicle"));

		
}

void AVehicle_Base::HandleChaosMovement(bool turnon)
{
	if (turnon)
	{
		ChaosVehicleMovement->Activate();
		ChaosVehicleMovement->SetComponentTickEnabled(true);
	}
	else
	{
		ChaosVehicleMovement->Deactivate();
		ChaosVehicleMovement->SetComponentTickEnabled(false);
	}
}



