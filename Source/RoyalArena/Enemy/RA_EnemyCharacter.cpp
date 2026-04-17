// Dinis Miguel Costa - Todos os direitos reservados


#include "RA_EnemyCharacter.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "../AbilitySystem/RA_AttributeSet.h"
#include "../AbilitySystem/RA_AbilitySystemComponent.h"
#include "../GameplayTags/RATags.h"
#include "AIController.h"

ARA_EnemyCharacter::ARA_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<URA_AbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<URA_AttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ARA_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* ARA_EnemyCharacter::GetAttributeSet() const
{
	return AttributeSet;
}

void ARA_EnemyCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, bIsBeingLaunched);
}

void ARA_EnemyCharacter::StopMovementUntilLanded()
{
	bIsBeingLaunched = true;
	
	AAIController* AIController = GetController<AAIController>();

	if (!IsValid(AIController)) return;
	
	AIController->StopMovement();
	
	if (!LandedDelegate.IsAlreadyBound(this, &ThisClass::EnableMovementOnLanded))
	{
		LandedDelegate.AddDynamic(this,  &ThisClass::EnableMovementOnLanded);
	}
}

void ARA_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(GetAbilitySystemComponent())) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);

	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

	if (!HasAuthority()) return;

	InitializeAttributes();

	GiveStartupAbilities();

	URA_AttributeSet* RAAttributeSet = Cast<URA_AttributeSet>(GetAttributeSet());

	if (!IsValid(RAAttributeSet)) return;

	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(
		RAAttributeSet->GetHealthAttribute()
	).AddUObject(this, &ARA_EnemyCharacter::OnHealthChanged);
}

void ARA_EnemyCharacter::HandleDeath()
{
	AAIController* AIController = GetController<AAIController>();

	if (!IsValid(AIController)) return;
	
	AIController->StopMovement();
}

void ARA_EnemyCharacter::EnableMovementOnLanded(const FHitResult& Hit)
{
	bIsBeingLaunched = false;
	
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, RATags::Events::Enemy::EndAttack, FGameplayEventData());
	
	LandedDelegate.RemoveAll(this);
}

void ARA_EnemyCharacter::ApplyKnockbackStun(float Duration)
{
	UE_LOG(LogTemp, Warning, TEXT("STUN START - Duration: %f"), Duration);
    
	bIsStunned = true;

	GetWorldTimerManager().SetTimer(
		StunTimerHandle,
		this,
		&ARA_EnemyCharacter::OnStunEnd,
		Duration,
		false
	);
    
	// Verifica se o timer foi criado
	UE_LOG(LogTemp, Warning, TEXT("TIMER VALID: %s"), 
		GetWorldTimerManager().IsTimerActive(StunTimerHandle) ? TEXT("YES") : TEXT("NO"));
}

void ARA_EnemyCharacter::OnStunEnd()
{
	UE_LOG(LogTemp, Warning, TEXT("STUN END"));
    
	bIsStunned = false;

	FGameplayEventData Payload;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		this,
		FGameplayTag::RequestGameplayTag(TEXT("RATags.Events.Enemy.KnockbackEnd")),
		Payload
	);
	
}