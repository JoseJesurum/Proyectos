// Dinis Miguel Costa - Todos os direitos reservados


#include "RA_Primary.h"
#include "Engine/OverlapResult.h"
#include "AbilitySystemBlueprintLibrary.h"


void URA_Primary::SendHitReactEventToActors(const TArray<AActor*>& ActorsHit)
{
	for (AActor* HitActor : ActorsHit)
	{
		if (IsValid(HitActor))
		{
			FGameplayTag RATag_HitReact = FGameplayTag::RequestGameplayTag(FName("RATags.Events.Enemy.HitReact"));

			FGameplayEventData Payload;

			Payload.Instigator = GetAvatarActorFromActorInfo();

			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
				HitActor,
				RATag_HitReact,
				Payload
			);
		}

	}
}
