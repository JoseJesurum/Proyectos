// Dinis Miguel Costa - Todos os direitos reservados


#include "RA_BlueprintLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "../Characters/RA_BaseCharacter.h"
#include "Engine/OverlapResult.h"
#include "RoyalArena/AbilitySystem/RA_AttributeSet.h"
#include "RoyalArena/GameplayTags/RATags.h"

EHitDirection URA_BlueprintLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator)
{
	const float Dot = FVector::DotProduct(TargetForward, ToInstigator);

	if (Dot < -.5f)
	{
		return EHitDirection::Back;
	}

	if (Dot < .5f)
	{
		// Either left or right
		const FVector Cross = FVector::CrossProduct(TargetForward, ToInstigator);

		if (Cross.Z < 0.f)
		{
			return EHitDirection::Left;
		}
		else
		{
			return EHitDirection::Right;
		}
	}

	return EHitDirection::Front;
}

FName URA_BlueprintLibrary::GetHitDirectionName(const EHitDirection HitDirection)
{
	switch (HitDirection)
	{
	case EHitDirection::Front:
		return FName("Front");
	case EHitDirection::Back:
		return FName("Back");
	case EHitDirection::Left:
		return FName("Left");
	case EHitDirection::Right:
		return FName("Right");
	default:
		return FName("None");
	}
}

FClosestActorWithTagResult URA_BlueprintLibrary::FindClosestActorWithTag(UObject* WorldContextObject, const FVector& Origin, const FName& Tag)
{
	TArray<AActor*> ActorsWithTag;

	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, OUT ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();

	AActor* ClosestActor = nullptr;

	for (AActor* Actor : ActorsWithTag)
	{
		if (!IsValid(Actor)) continue;

		ARA_BaseCharacter* BaseCharacter = Cast<ARA_BaseCharacter>(Actor);

		if (!IsValid(BaseCharacter) || !BaseCharacter->IsAlive()) continue;

		const float Distance = FVector::Dist(Origin, Actor->GetActorLocation());

		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestActor = Actor;
		}
	}

	FClosestActorWithTagResult Result;

	Result.Actor = ClosestActor;

	Result.Distance = ClosestDistance;

	return Result;
}

void URA_BlueprintLibrary::SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, UObject* OptionalParticleSystem)
{
	ARA_BaseCharacter* PlayerCharacter = Cast<ARA_BaseCharacter>(Target);
	
	if (!IsValid(PlayerCharacter)) return;
	
	if (!PlayerCharacter->IsAlive()) return;
	
	URA_AttributeSet* AttributeSet = Cast<URA_AttributeSet>(PlayerCharacter->GetAttributeSet());
	
	if (!IsValid(AttributeSet)) return;
	
	const bool bLethal = AttributeSet->GetHealth() - Damage <= 0.0f;	
	
	const FGameplayTag EventTag = bLethal ? RATags::Events::Player::Death : RATags::Events::Player::HitReact;
	
	Payload.OptionalObject = OptionalParticleSystem;
	
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(PlayerCharacter, EventTag, Payload);
	
	UAbilitySystemComponent* TargetASC = PlayerCharacter->GetAbilitySystemComponent();
	
	if (!IsValid(TargetASC)) return;
	
	FGameplayEffectContextHandle ContextHandle = TargetASC->MakeEffectContext();
	
	FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeOutgoingSpec(DamageEffect, 1.f, ContextHandle);
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DataTag, -Damage);
	
	TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

TArray<AActor*> URA_BlueprintLibrary::HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitboxElevationOffset, float HitBoxForwardOffset, bool bDrawDebugs)
{
	if(!IsValid(AvatarActor)) return TArray<AActor*>();
	
	FCollisionQueryParams QueryParams;

	FCollisionResponseParams ResponseParams;

	ResponseParams.CollisionResponse.SetAllChannels(ECollisionResponse::ECR_Ignore);

	ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);

	TArray<FOverlapResult> OverlapResults;

	FCollisionShape SphereShape = FCollisionShape::MakeSphere(HitBoxRadius);

	const FVector Forward = AvatarActor->GetActorForwardVector() * HitBoxForwardOffset;

	const FVector Location = AvatarActor->GetActorLocation() + Forward + FVector(0.f, 0.f, HitboxElevationOffset);

	UWorld* World = GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull);
	
	if(!IsValid(World)) return TArray<AActor*>();
	
	World->OverlapMultiByChannel(
		OverlapResults,
		Location,
		FQuat::Identity,
		ECC_Visibility,
		SphereShape,
		QueryParams,
		ResponseParams
	);

	TArray<AActor*> ActorsHit;

	for (const FOverlapResult& Result : OverlapResults)
	{
		ARA_BaseCharacter* BaseCharacter = Cast<ARA_BaseCharacter>(Result.GetActor());

		if (!IsValid(BaseCharacter)) continue;
		
		if (!BaseCharacter->IsAlive()) continue;
		
		ActorsHit.AddUnique(BaseCharacter);
	}

	if (bDrawDebugs)
	{
		DrawHitboxOverlapDebugs(AvatarActor, OverlapResults, Location, HitBoxRadius);
	}

	return ActorsHit;
}

void URA_BlueprintLibrary::DrawHitboxOverlapDebugs(const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitboxLocation, float HitBoxRadius)
{
	if (!IsValid(WorldContextObject)) return;
	
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	
	if(!IsValid(World)) return;
	
	DrawDebugSphere(World, HitboxLocation, HitBoxRadius, 16, FColor::Red, false, 3.f);

	for (const FOverlapResult& Result : OverlapResults)
	{
		if (IsValid(Result.GetActor()))
		{
			FVector DebugLocation = Result.GetActor()->GetActorLocation();

			DebugLocation.Z += 100.f;

			DrawDebugSphere(World, DebugLocation, 30.f, 10, FColor::Green, false, 3.f);
		}
	}	
}

