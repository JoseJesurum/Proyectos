// Dinis Miguel Costa - Todos os direitos reservados

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace RATags
{
	namespace SetByCaller
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Projectile);	
	}
	
	namespace RAAbilities
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Primary);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
	}

	namespace Events
	{		
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(KillScored);

		namespace Enemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
			
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeTraceHit);
		}
		
		namespace Player
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
			
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
		}
	}
}

	