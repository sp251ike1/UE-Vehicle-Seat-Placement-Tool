#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Data/VehicleData.h"
#include "MSV_SeatPreviewActor.generated.h"

class UBillboardComponent;

UCLASS() 
class MULTISEATVEHICLESTOOLKIT_API AMSV_SeatPreviewActor : public AActor
{
	GENERATED_BODY()
	
	public:
		AMSV_SeatPreviewActor();

		//Index in the seat array this actor represents
		int32 SeatIndex;

		void Initialize(const int32 InIndex, const FSeatData& Data);
		void ApplyToSeatData(FSeatData& OutData) const;
		virtual void PostEditMove(bool bFinished) override;

		virtual void Tick(float DeltaSeconds) override;

		//allows updating the transform when seat data changes/when seats are moved in viewport
		//void InitializeSeatPreview(const FTransform & SeatTransform);

	protected:

#if WITH_EDITORONLY_DATA
		//Used for visualization
		UPROPERTY()
		UBillboardComponent* EditorIcon;

		FSeatData CachedSeatData;
#endif

};