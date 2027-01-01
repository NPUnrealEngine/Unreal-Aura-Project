// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "AuraSettings.generated.h"

/**
 * 
 */
UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Aura Game Settings"))
class AURA_API UAuraSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	/**
	 * Map name for the first time game start 
	 */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Aura | Maps")
	FString DefaultMapName;

	/**
	 * Map to load for the first time game start 
	 */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Aura | Maps")
	TSoftObjectPtr<UWorld> DefaultMap;
	
	/**
	 * Define game maps
	 */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="Aura | Maps")
	TMap<FString, TSoftObjectPtr<UWorld>> MapDefinitions;
	
public:
	UFUNCTION(BlueprintPure, Category="Aura | Game Settings", meta=(DisplayName="Get Aura Game Settings"))
	static const UAuraSettings* Get() { return GetDefault<UAuraSettings>(); }
};
