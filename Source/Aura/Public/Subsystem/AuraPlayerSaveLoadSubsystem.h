// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "AuraPlayerSaveLoadSubsystem.generated.h"

class UAuraSaveGameData;
class UMVVM_LoadSlot;
/**
 * 
 */
UCLASS()
class AURA_API UAuraPlayerSaveLoadSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
	
public:
	static UAuraPlayerSaveLoadSubsystem* Get(const UObject* WorldContextObject);
	
	/**
	 * Save game data
	 * @param LoadSlot LoadSlot ViewModel 
	 * @param SlotIndex Index of slot
	 */
	static void SaveSlotData(const UMVVM_LoadSlot* LoadSlot, int32 SlotIndex);
	
	/**
	 * Get saved game data
	 * @param SlotName Slot name
	 * @param SlotIndex Index of slot
	 * @return 
	 */
	static UAuraSaveGameData* GetSaveSlotData(const FString& SlotName, int32 SlotIndex);

	/**
	 * 
	 * @param SlotName 
	 * @param SlotIndex 
	 * @return True if delete saved game data otherwise false which either
	 * saved game data doesn't exist or delete saved game data fail
	 */
	static bool DeleteSlotData(const FString& SlotName, int32 SlotIndex);
};
