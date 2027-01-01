// NP Game Developer


#include "Subsystem/AuraPlayerSaveLoadSubsystem.h"
#include "Game/UAuraSaveGameData.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ViewModel/MVVM_LoadSlot.h"

UAuraPlayerSaveLoadSubsystem* UAuraPlayerSaveLoadSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	checkf(World, TEXT("Unable to get UWorld"));
	return ULocalPlayer::GetSubsystem<UAuraPlayerSaveLoadSubsystem>(World->GetFirstLocalPlayerFromController());
}

void UAuraPlayerSaveLoadSubsystem::SaveSlotData(const UMVVM_LoadSlot* LoadSlot, int32 SlotIndex)
{
	/*
	 * Delete save game data if save game data already exists, 
	 */
	if (UGameplayStatics::DoesSaveGameExist(LoadSlot->LoadSlotName, SlotIndex))
	{
		UGameplayStatics::DeleteGameInSlot(LoadSlot->LoadSlotName, SlotIndex);
	}
	
	/*
	 * Create new save game data
	 */
	USaveGame* SaveGameObject = UGameplayStatics::CreateSaveGameObject(UAuraSaveGameData::StaticClass());
	UAuraSaveGameData* SaveGameData = Cast<UAuraSaveGameData>(SaveGameObject);
	
	/*
	 * Update save game data
	 */
	LoadSlot->WriteToSaveGameData(SaveGameData);
	
	/*
	 * Save game data to disk
	 */
	UGameplayStatics::SaveGameToSlot(SaveGameData, LoadSlot->LoadSlotName, SlotIndex);
}

UAuraSaveGameData* UAuraPlayerSaveLoadSubsystem::GetSaveSlotData(const FString& SlotName, int32 SlotIndex)
{
	USaveGame* SaveGameObject = nullptr;
	
	/*
	 * If save game data exists then load it from disk otherwise
	 * create a new one, which will not save to disk
	 */
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		SaveGameObject = UGameplayStatics::LoadGameFromSlot(SlotName, SlotIndex);
	}
	else
	{
		SaveGameObject = UGameplayStatics::CreateSaveGameObject(UAuraSaveGameData::StaticClass());
	}
	
	UAuraSaveGameData* SaveGameData = Cast<UAuraSaveGameData>(SaveGameObject);
	return SaveGameData;
}

bool UAuraPlayerSaveLoadSubsystem::DeleteSlotData(const FString& SlotName, int32 SlotIndex)
{
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		return UGameplayStatics::DeleteGameInSlot(SlotName, SlotIndex);
	}
	return false;
}
