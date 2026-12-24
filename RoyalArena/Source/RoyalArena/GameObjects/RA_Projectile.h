// Dinis Miguel Costa - Todos os direitos reservados

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RA_Projectile.generated.h"

/**
 * Forward declarations
 */
class UProjectileMovementComponent;
class UGameplayEffect;

UCLASS()
class ROYALARENA_API ARA_Projectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARA_Projectile();
	
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Royal|Damage", meta = (ExposeOnSpawn, ClampMin="0.0"))
	float Damage{10.f};
	
	UFUNCTION(BlueprintImplementableEvent, Category="Royal|Projectile")
	void SpawnImpactEffects();

private:
	
	UPROPERTY(VisibleAnywhere, Category="Royal|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, Category="Royal|Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;
};	

