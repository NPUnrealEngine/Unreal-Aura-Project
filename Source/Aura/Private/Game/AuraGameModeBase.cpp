// NP Game Developer


#include "Game/AuraGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Settings/AuraSettings.h"
#include "UI/ViewModel/MVVM_LoadSlot.h"

void AAuraGameModeBase::TravelToMap(UMVVM_LoadSlot* LoadSlot)
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(
		LoadSlot, 
		UAuraSettings::Get()->MapDefinitions.FindChecked(LoadSlot->GetMapName())
	);
}

void AAuraGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	const UAuraSettings* Settings = UAuraSettings::Get();
	Maps.Add(Settings->DefaultMapName, Settings->DefaultMap);
}
