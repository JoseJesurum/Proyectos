// Dinis Miguel Costa - Todos os direitos reservados

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RA_BlueprintLibrary.generated.h"


UENUM(BlueprintType)
enum class EHitDirection: uint8
{
	Front UMETA(DisplayName = "Front"),
	Back UMETA(DisplayName = "Back"),
	Left UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right"),
	None UMETA(DisplayName = "None")
};

USTRUCT(BlueprintType)
struct FClosestActorWithTagResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> Actor;

	UPROPERTY(BlueprintReadWrite)
	float Distance = 0.f;
};

UCLASS()
class ROYALARENA_API URA_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category = "Royal Arena|Utils|Hit Direction")
	static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);

	UFUNCTION(BlueprintPure, Category = "Royal Arena|Utils|Hit Direction")
	static FName GetHitDirectionName(const EHitDirection HitDirection);

	UFUNCTION(BlueprintCallable)
	static FClosestActorWithTagResult FindClosestActorWithTag(UObject* WorldContextObject, const FVector& Origin, const FName& Tag, float SearchRange);

	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride,  UObject* OptionalParticleSystem = nullptr);

	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride,  UObject* OptionalParticleSystem = nullptr);
	
	UFUNCTION(BlueprintCallable, Category = "Royal|Abilities")
    static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitboxElevationOffset, float HitBoxForwardOffset = 0.f, bool bDrawDebugs = false);

	static void DrawHitboxOverlapDebugs(const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitboxLocation, float HitBoxRadius);

    UFUNCTION(BlueprintCallable, Category = "Royal|Abilities")
    static TArray<AActor*> ApplyKnockback(AActor* AvatarActor, float InnerRadius, float OuterRadius, float LaunchForceMagnitude,  const TArray<AActor*>& HitActors, float RotationAngle = 45.f, bool bDrawDebugs = false);
};