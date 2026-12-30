// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AuraGameModeBase.generated.h"

class ULoadMenuSaveGame;
class USaveGame;
class UMVVM_LoadSlot;
class UAbilityInfo;
class UCharacterClassInfo;
/**
 * 
 */
UCLASS()
class AURA_API AAuraGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="Character Class Defaults")
	TObjectPtr<UCharacterClassInfo> CharacterClassInfo;
	
	UPROPERTY(EditDefaultsOnly, Category="Ability info")
	TObjectPtr<UAbilityInfo> AbilityInfo;
	
	UPROPERTY(EditDefaultsOnly, Category="SaveLoad")
	TSubclassOf<USaveGame> LoadMenuSaveGameClass;
	
	UPROPERTY(EditDefaultsOnly, Category="Map | Default")
	FString DefaultMapName;
	
	UPROPERTY(EditDefaultsOnly, Category="Map | Default")
	TSoftObjectPtr<UWorld> DefaultMap;
	
	UPROPERTY(EditDefaultsOnly, Category="Map | Collection")
	TMap<FString, TSoftObjectPtr<UWorld>> Maps;
	
public:
	/**
	 * Save game data
	 * @param LoadSlot LoadSlot ViewModel 
	 * @param SlotIndex Index of slot
	 */
	void SaveSlotData(UMVVM_LoadSlot* LoadSlot, int32 SlotIndex);

	/**
	 * Get saved game data
	 * @param SlotName Slot name
	 * @param SlotIndex Index of slot
	 * @return 
	 */
	ULoadMenuSaveGame* GetSaveSlotData(const FString& SlotName, int32 SlotIndex) const;

	/**
	 * Delete saved game data
	 * @param SlotName 
	 * @param SlotIndex 
	 */
	static void DeleteSlotData(const FString& SlotName, int32 SlotIndex);
	
	void TravelToMap(UMVVM_LoadSlot* LoadSlot);
	
protected:
	virtual void BeginPlay() override;
};
