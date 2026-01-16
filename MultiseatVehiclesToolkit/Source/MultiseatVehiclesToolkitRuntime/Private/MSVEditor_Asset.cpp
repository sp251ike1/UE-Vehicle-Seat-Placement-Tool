//MSVEditor_Asset.cpp
#include "MSVEditor_Asset.h"

//container for detecting and responding to changes in the editor data 
void UMSVEditor_Asset::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName PropertyName = PropertyChangedEvent.GetPropertyName();
	UE_LOG(LogTemp, Warning, TEXT("PostEditChangeProperty: Asset instance = %p"), this);

	//if vehicle mesh changes
	if (PropertyName == GET_MEMBER_NAME_CHECKED(FVehicleData, VehicleMesh))
	{
		UE_LOG(LogTemp, Warning, TEXT("Vehicle mesh changed in editor!"));
		OnMeshChanged.Broadcast();	//triggers live preview update

	}

	//if seat changes
	if (PropertyName == GET_MEMBER_NAME_CHECKED(FVehicleData, Seats))
	{
		UE_LOG(LogTemp, Warning, TEXT("Seats array changed, broadcasting!"));
		//let editor UI know the array changed
		OnSeatsChanged.Broadcast();
	}
}


