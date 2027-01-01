// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "UAuraSaveGameData.generated.h"

class UMVVM_LoadSlot;

UENUM(BlueprintType)
enum ESaveSlotStatus
{
	Vacant,
	EnterName,
	Taken
};

/**
 * 
 */
UCLASS()
class AURA_API UAuraSaveGameData : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	FString SlotName = FString();
	
	UPROPERTY()
	int32 SlotIndex = 0;
	
	UPROPERTY()
	FString PlayerName = FString("Default Name");
	
	UPROPERTY()
	TEnumAsByte<ESaveSlotStatus> SlotSatus = Vacant;
	
	UPROPERTY()
	FString MapName = FString("Default Map Name");
};
