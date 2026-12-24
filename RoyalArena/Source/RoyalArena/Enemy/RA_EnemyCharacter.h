// Dinis Miguel Costa - Todos os direitos reservados

#pragma once

#include "CoreMinimal.h"
#include "../Characters/RA_BaseCharacter.h"
#include "Net/UnrealNetwork.h"
#include "RA_EnemyCharacter.generated.h"

/**
* Forward Declarations
*/

class URA_AbilitySystemComponent;
class UAttributeSet;
class URA_AttributeSet;

/**
 * 
 */
UCLASS()
class ROYALARENA_API ARA_EnemyCharacter : public ARA_BaseCharacter
{
	GENERATED_BODY()

public:

	ARA_EnemyCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UAttributeSet* GetAttributeSet() const override;
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void StopMovementUntilLanded();
	
	// Knockback Stun
	UFUNCTION(BlueprintCallable)
    void ApplyKnockbackStun(float Duration);
	
	UFUNCTION(BlueprintPure)
	bool IsStunned() const { return bIsStunned; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Royal|AI")
	float AcceptanceRadius = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Royal|AI")
	float MinAttackDelay = .1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Royal|AI")
	float MaxAttackDelay = .5f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)	
	bool bIsBeingLaunched = false;

protected:

	virtual void BeginPlay() override;

	virtual void HandleDeath() override;

private:
	
	UFUNCTION()
	void EnableMovementOnLanded(const FHitResult& Hit);
	
	UPROPERTY()
	bool bIsStunned = false;

	FTimerHandle StunTimerHandle;

	void OnStunEnd();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<URA_AbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<URA_AttributeSet> AttributeSet;
};
