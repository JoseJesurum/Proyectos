// Dinis Miguel Costa - Todos os direitos reservados


#include "RA_Projectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Gameframework/ProjectileMovementComponent.h"
#include "RoyalArena/Characters/RA_PlayerCharacter.h"
#include "RoyalArena/GameplayTags/RATags.h"
#include "RoyalArena/Utils/RA_BlueprintLibrary.h"

// Sets default values
ARA_Projectile::ARA_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	
	bReplicates = true;
}

void ARA_Projectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	
	ARA_PlayerCharacter* PlayerCharacter = Cast<ARA_PlayerCharacter>(OtherActor);
	
	if (!IsValid(PlayerCharacter) || !PlayerCharacter->IsAlive()) return;
	
	UAbilitySystemComponent* AbilitySystemComponent = PlayerCharacter->GetAbilitySystemComponent();
	
	if (!IsValid(AbilitySystemComponent) || !HasAuthority()) return;
	
	FGameplayEventData Payload;
	
	Payload.Instigator = GetOwner();
	
	Payload.Target = PlayerCharacter;
	
	URA_BlueprintLibrary::SendDamageEventToPlayer(PlayerCharacter, DamageEffect, Payload, RATags::SetByCaller::Projectile, Damage, RATags::None);
		
	SpawnImpactEffects();
	
	Destroy();
}
