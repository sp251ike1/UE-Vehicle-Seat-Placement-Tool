#include "MSV_SeatPreviewActor.h"
#include "Components/BillboardComponent.h"
#include "Editor.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

AMSV_SeatPreviewActor::AMSV_SeatPreviewActor()
{
	SetFlags(RF_Transient);
	SetActorEnableCollision(false);
	bIsEditorOnlyActor = true;

	EditorIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("Billboard"));
	RootComponent = EditorIcon;
	EditorIcon->SetHiddenInGame(true);		//<-- is this necessary
	EditorIcon->bIsScreenSizeScaled = true;
	//EditorIcon->bSelectable = true;

	//SetIsTemporarilyHiddenInEditor(false);
	//EditorIcon->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	//EditorIcon->SetCollisionResponseToAllChannels(ECR_Ignore);
	//EditorIcon->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	//SetActorTickEnabled(true);
	//SetActorHiddenInGame(true);                      // okay, but doesn’t disable ticking
	//SetIsTemporarilyHiddenInEditor(false);          // good, makes it visible in editor



	// Optional icon sprite
	//static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Engine/EditorResources/S_Knot"));
	//if (IconTexture.Succeeded())
	//{
		//EditorIcon->SetSprite(IconTexture.Object);
	//}

}


void AMSV_SeatPreviewActor::Initialize(const int32 InIndex, const FSeatData& Data)
{
	SeatIndex = InIndex;
	CachedSeatData = Data;
	SetActorTransform(Data.SeatTransform);
}

void AMSV_SeatPreviewActor::ApplyToSeatData(FSeatData& OutData) const
{
	OutData.SeatTransform = GetActorTransform();
}

void AMSV_SeatPreviewActor::PostEditMove(bool bFinished)
{
	if (bFinished)
	{
		//broadcast something like onseatmoved
	}
}

void AMSV_SeatPreviewActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UE_LOG(LogTemp, Warning, TEXT("HELLO FROM EVENT TICK"));

	UE_LOG(LogTemp, Warning, TEXT("SeatPreviewActor world: %s"), *GetWorld()->GetName());
	UE_LOG(LogTemp, Warning, TEXT("SeatPreviewActor ID %d Tick fired (DeltaTime = %f)"), SeatIndex, DeltaSeconds);
	UE_LOG(LogTemp, Warning, TEXT("World type: %d"), (int32)GetWorld()->WorldType);

	if (IsSelected())
	{
		UE_LOG(LogTemp, Warning, TEXT("SeatPreviewActor %d is selected."), SeatIndex);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SeatPreviewActor: NOT SELECTED"));
	}
}
