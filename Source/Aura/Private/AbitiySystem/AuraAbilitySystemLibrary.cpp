// Fill out your copyright notice in the Description page of Project Settings.


#include "AbitiySystem/AuraAbilitySystemLibrary.h"

#include "AuraAbilityTypes.h"
#include "Character/AuraCharacterBase.h"
#include "Engine/OverlapResult.h"
#include "Game/AuraGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/AuraPlayerState.h"
#include "UI/HUD/AuraHUD.h"

UOverlayWidgetController* UAuraAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController *PC=UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		if (AAuraHUD*AuraHUD=Cast<AAuraHUD>(PC->GetHUD()))
		{
			AAuraPlayerState*PS=PC->GetPlayerState<AAuraPlayerState>();
			//获取能力组件和属性集
			
			UAbilitySystemComponent *ASC =PS->GetAbilitySystemComponent();
			UAttributeSet *AS=PS->GetAttributeSet();
			FWidgetControllerParams WidgetControllerParams(PC,PS,ASC,AS);
			return AuraHUD->GetOverlayWighetController(WidgetControllerParams);
		} 
	}
	return nullptr;
}

UAttributMenuWidgetController* UAuraAbilitySystemLibrary::GetAttributeMenuWidgetController(
	const UObject* WorldContextObject)
{
	if (APlayerController *PC=UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		if (AAuraHUD*AuraHUD=Cast<AAuraHUD>(PC->GetHUD()))
		{
			AAuraPlayerState*PS=PC->GetPlayerState<AAuraPlayerState>();
			//获取能力组件和属性集
			
			UAbilitySystemComponent *ASC =PS->GetAbilitySystemComponent();
			UAttributeSet *AS=PS->GetAttributeSet();
			FWidgetControllerParams WidgetControllerParams(PC,PS,ASC,AS);
			return AuraHUD->GetAttributMenuWighetController(WidgetControllerParams);
		} 
	}
	return nullptr;
}

void UAuraAbilitySystemLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject,ECharacterClass CharacterClass, float Level,UAbilitySystemComponent*ASC)
{
	//因为敌方的职业信息在游戏模式 
	AAuraGameModeBase*AGMB=Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AGMB==nullptr)return;
	
	AActor*AvatarActor=ASC->GetAvatarActor();
	
	FGameplayEffectContextHandle ContextHandle =ASC->MakeEffectContext();
	ContextHandle .AddSourceObject(AvatarActor);
	
	FCharacterClassDefaultInfo ClassDefaultInfo=AGMB->CharaterClassInfo->GetCharacterClassInformation(CharacterClass);
	//施加一个游戏效果
	FGameplayEffectSpecHandle PrimaryAttributesSpecHandle=ASC->MakeOutgoingSpec(ClassDefaultInfo.PrimaryAttributes,Level,ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributesSpecHandle.Data.Get());
	
	FGameplayEffectSpecHandle SecondaryAttributesSpecHandle=ASC->MakeOutgoingSpec(AGMB->CharaterClassInfo->SecondaryAttributes,Level,ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());
	
	FGameplayEffectSpecHandle SVitalAttributesSpecHandle=ASC->MakeOutgoingSpec(AGMB->CharaterClassInfo->VitalAttributes,Level,ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SVitalAttributesSpecHandle.Data.Get());
	
}

void UAuraAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, ECharacterClass CharacterClass,UAbilitySystemComponent* ASC)
{
	UCharaterClassInfo* CharaterClassInfo=GetCharaterClassInfo(WorldContextObject);
	if (CharaterClassInfo==nullptr)return;
	for (auto AbilityClass:CharaterClassInfo->CommonAbilities)
	{
		FGameplayAbilitySpec AbilitySpec=FGameplayAbilitySpec(AbilityClass,1);
		ASC->GiveAbility(AbilitySpec);
	}
	FCharacterClassDefaultInfo DefaultInfo=CharaterClassInfo->GetCharacterClassInformation(CharacterClass);
	for (auto AbilityClass :DefaultInfo.StartupAbilities)
	{
		
		ICombatInterface* CombatInterface=Cast<ICombatInterface>(ASC->GetAvatarActor());
		if (CombatInterface)
		{
			FGameplayAbilitySpec AbilitySpec=FGameplayAbilitySpec(AbilityClass,CombatInterface->GetLevel());
			ASC->GiveAbility(AbilitySpec);
			
		}
		
	}
}

UCharaterClassInfo* UAuraAbilitySystemLibrary::GetCharaterClassInfo(const UObject* WorldContextObject)
{
	AAuraGameModeBase* AuraGameMode=Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode==nullptr)return nullptr;
	
	return AuraGameMode->CharaterClassInfo;
}

bool UAuraAbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	const FAuraGameplayEffectContext*AuraGameplayEffectContext=static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get());
	if (AuraGameplayEffectContext)
	{
		return  AuraGameplayEffectContext->IsBlockedHit();
	}
	
	return false;
}

bool UAuraAbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	const FAuraGameplayEffectContext*AuraGameplayEffectContext=static_cast<const FAuraGameplayEffectContext*>(EffectContextHandle.Get());
	if (AuraGameplayEffectContext)
	{
		return  AuraGameplayEffectContext->IsCriticalHit();
	}
	
	return false;
}

void UAuraAbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit)
{
	FAuraGameplayEffectContext*AuraGameplayEffectContext=static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get());
	if (AuraGameplayEffectContext)
	{
		AuraGameplayEffectContext->SetIsBlockedHit(bInIsBlockedHit);
	}
}

void UAuraAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInIsCriticalHit)
{
	FAuraGameplayEffectContext*AuraGameplayEffectContext=static_cast<FAuraGameplayEffectContext*>(EffectContextHandle.Get());
	if (AuraGameplayEffectContext)
	{
		AuraGameplayEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}

void UAuraAbilitySystemLibrary::GetLivePlayersWithRadius(const UObject *WordContestObject, TArray<AActor*>&OutOverlappingActors,const TArray<AActor*>&ActorsToIgnore,const float Radius,const FVector&SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	//添加忽略的对象
	SphereParams.AddIgnoredActors(ActorsToIgnore);
	
	if (UWorld* World = GEngine->GetWorldFromContextObject(WordContestObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		TArray<FOverlapResult> Overlaps;
		World->OverlapMultiByObjectType
		(Overlaps, SphereOrigin, FQuat::Identity, 
			FCollisionObjectQueryParams
			(FCollisionObjectQueryParams::InitType::AllDynamicObjects), 
			FCollisionShape::MakeSphere(Radius), SphereParams);
		
		for (FOverlapResult& Overlap : Overlaps)
		{
			//这个actor是否实现了该接口
			bool ImplementsCombatInferface=Overlap.GetActor()->Implements<UCombatInterface>();
		
			if (ImplementsCombatInferface)
			{
				//没有明白为啥这么写  Execute_IsDead(Overlap.GetActor())  
				bool IsAlive=!ICombatInterface::Execute_IsDead(Overlap.GetActor());
				if (IsAlive)
				{
					//这个是防止重复添加
					OutOverlappingActors.AddUnique(Overlap.GetActor());
				}
				
			}
			
		}
		
	}
	
}

bool UAuraAbilitySystemLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
	bool FirstIsPlayer=FirstActor->ActorHasTag(FName("Player"));
	
	bool SecondIsPlayer=SecondActor->ActorHasTag(FName("Player"));
	
	bool FirstIsEnemy=FirstActor->ActorHasTag(FName("Enemy"));
	
	bool SecondIsEnemy=SecondActor->ActorHasTag(FName("Enemy"));
	
	//是否都是玩家
	bool BothArePlayers=FirstIsPlayer && SecondIsPlayer;
	//是否都是敌人
	bool BothAreEnemy=FirstIsEnemy && SecondIsEnemy;
	
	//是否是朋友
	bool Friends=BothArePlayers || BothAreEnemy;
	
	return !Friends;
}
