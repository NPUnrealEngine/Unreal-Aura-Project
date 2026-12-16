// NP Game Developer


#include "AbilitySystem/Abilities/AuraFireBlast.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Actors/AuraFireBall.h"

FString UAuraFireBlast::GetDescription(int32 Level)
{
	const int32 ScalableDamage =  Damage.GetValueAtLevel(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	
	return FString::Printf(TEXT(
			// Title
			"<Title>Fire Bast</>\n\n"
			
			// Detail
			"<Small>Level</> <Level>%d</>\n"
			"<Small>Mana Cost</> <ManaCost>%.1f</>\n"
			"<Small>Cooldown</> <ManaCost>%.1f</>\n\n"
			
			// Description
			"<Default>Launch %d </>"
			"<Default>fire balls in all directions, each coming back and </>"
			"<Default>exploding upon return, causing </>"
			"<Damage>%d </>"
			"<Default>radial fire damage with a chance to burn</>"), 
			
			// Values
			Level, 
			ManaCost,
			Cooldown,
			NumFireBalls,
			ScalableDamage);
}

FString UAuraFireBlast::GetNextLevelDescription(int32 Level)
{
	return GetDescription(Level);
}

TArray<AAuraFireBall*> UAuraFireBlast::SpawnFireBalls()
{
	TArray<AAuraFireBall*> FireBalls;
	
	// We only spawn projectile on server
	const bool IsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!IsServer) return FireBalls;
	
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector Location = GetAvatarActorFromActorInfo()->GetActorLocation();
	
	TArray<FRotator> Rotators = UAuraAbilitySystemLibrary::EvenlySpaceRotators(
		Forward, 
		FVector::UpVector, 
		360.f, 
		NumFireBalls
	);
	
	for (const FRotator& Rotator : Rotators)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(Location);
		SpawnTransform.SetRotation(Rotator.Quaternion());
		
		AAuraFireBall* FireBall = GetWorld()->SpawnActorDeferred<AAuraFireBall>(
			FireBallClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			CurrentActorInfo->PlayerController->GetPawn(),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);
		
		FDamageEffectParams DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
		FireBall->DamageEffectParams = DamageEffectParams;
		FireBall->ReturnToActor = GetAvatarActorFromActorInfo();
		
		FDamageEffectParams ExplosionDamageParams = MakeDamageEffectParamsFromClassDefaults();
		FireBall->ExplosionDamageParams = ExplosionDamageParams;
		
		FireBall->SetOwner(GetAvatarActorFromActorInfo());
		
		FireBalls.AddUnique(FireBall);
		
		FireBall->FinishSpawning(SpawnTransform);
	}
	return FireBalls;
}
