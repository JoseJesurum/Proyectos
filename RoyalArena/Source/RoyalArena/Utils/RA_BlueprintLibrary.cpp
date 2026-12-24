// Dinis Miguel Costa - Todos os direitos reservados


#include "RA_BlueprintLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "../Characters/RA_BaseCharacter.h"
#include "Engine/OverlapResult.h"
#include "RoyalArena/AbilitySystem/RA_AttributeSet.h"
#include "RoyalArena/Enemy/RA_EnemyCharacter.h"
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

FClosestActorWithTagResult URA_BlueprintLibrary::FindClosestActorWithTag(UObject* WorldContextObject, const FVector& Origin, const FName& Tag, float SearchRange)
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

		if (ARA_BaseCharacter* SearchingCharacter = Cast<ARA_BaseCharacter>(WorldContextObject); IsValid(SearchingCharacter))
		{
			if (Distance > SearchingCharacter->SearchRange)
			{
				continue;
			}
			
		}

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

void URA_BlueprintLibrary::SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem)
{
	ARA_BaseCharacter* PlayerCharacter = Cast<ARA_BaseCharacter>(Target);
	
	if (!IsValid(PlayerCharacter)) return;
	
	if (!PlayerCharacter->IsAlive()) return;
	
	FGameplayTag EventTag;
	
	if (!EventTagOverride.MatchesTagExact(RATags::None))
	{
		EventTag = EventTagOverride;
	}
	else
	{
		URA_AttributeSet* AttributeSet = Cast<URA_AttributeSet>(PlayerCharacter->GetAttributeSet());
	
		if (!IsValid(AttributeSet)) return;
	
		const bool bLethal = AttributeSet->GetHealth() - Damage <= 0.0f;	
	
		EventTag = bLethal ? RATags::Events::Player::Death : RATags::Events::Player::HitReact;
	}
	
	Payload.OptionalObject = OptionalParticleSystem;
	
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(PlayerCharacter, EventTag, Payload);
	
	UAbilitySystemComponent* TargetASC = PlayerCharacter->GetAbilitySystemComponent();
	
	if (!IsValid(TargetASC)) return;
	
	FGameplayEffectContextHandle ContextHandle = TargetASC->MakeEffectContext();
	
	FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeOutgoingSpec(DamageEffect, 1.f, ContextHandle);
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DataTag, -Damage);
	
	TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void URA_BlueprintLibrary::SendDamageEventToPlayers(TArray<AActor*> Targets,
	const TSubclassOf<UGameplayEffect>& DamageEffect, FGameplayEventData& Payload, const FGameplayTag& DataTag,
	float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem)
{
	for (AActor* Target : Targets)
	{
		SendDamageEventToPlayer(Target, DamageEffect, Payload, DataTag, Damage, EventTagOverride, OptionalParticleSystem);
	}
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

TArray<AActor*> URA_BlueprintLibrary::ApplyKnockback(AActor* AvatarActor, float InnerRadius, float OuterRadius, float LaunchForceMagnitude,  const TArray<AActor*>& HitActors, float RotationAngle, bool bDrawDebugs)
{
	for (AActor* HitActor : HitActors)
	{
		ACharacter* HitCharacter = Cast<ACharacter>(HitActor);
		
		if (!IsValid(HitCharacter) || !IsValid(HitActor)) return TArray<AActor*>();
		
		const FVector HitCharacterLocation = HitCharacter->GetActorLocation();
		
		const FVector AvatarLocation = AvatarActor->GetActorLocation();
		
		const FVector ToHitActor = HitCharacterLocation - AvatarLocation;
		
		const float Distance = FVector::Dist(AvatarLocation, HitCharacterLocation);
		
		float LaunchForce = 0.f;
		
		if (Distance > OuterRadius)
		{
			continue;
		}
		else if (Distance <= InnerRadius)
		{
			LaunchForce = LaunchForceMagnitude;
		}
		else
		{
			const FVector2D FalloffRange(InnerRadius, OuterRadius);	
			
			const FVector2D LaunchForceRange(LaunchForceMagnitude, 0.f);
			
			LaunchForce = FMath::GetMappedRangeValueClamped(FalloffRange, LaunchForceRange, Distance);
		}
		
		FVector KnockbackForce = ToHitActor.GetSafeNormal();
		
		KnockbackForce.Z = 0.f;
		
		const FVector Right = KnockbackForce.RotateAngleAxis(90.f, FVector::UpVector);
		
		KnockbackForce = KnockbackForce.RotateAngleAxis(-RotationAngle, Right) * LaunchForce;
		
		if (bDrawDebugs)
		{
			UWorld* World = GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull);
			
			DrawDebugDirectionalArrow(World, HitCharacterLocation, HitCharacterLocation + KnockbackForce, 100.f, FColor::Green, false );	
		}
		if (ARA_EnemyCharacter* EnemyCharacter = Cast<ARA_EnemyCharacter>(HitCharacter); IsValid(EnemyCharacter))
		{
			EnemyCharacter->StopMovementUntilLanded();
		}
		
		HitCharacter->LaunchCharacter(KnockbackForce, true, true);	
		
		// Aplica stun pela duração do knockback
		if (ARA_EnemyCharacter* Enemy = Cast<ARA_EnemyCharacter>(HitCharacter))
		{
			// Calcula duração baseada na força (opcional, podes usar valor fixo)
			const float StunDuration = FMath::GetMappedRangeValueClamped(
				FVector2D(0.f, LaunchForceMagnitude),
				FVector2D(0.3f, 1.2f),
				LaunchForce
			);
    
			Enemy->ApplyKnockbackStun(StunDuration);
		}
	}
	
	return HitActors;
}