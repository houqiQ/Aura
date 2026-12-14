// Fill out your copyright notice in the Description page of Project Settings.


#include "AbitiySystem/Abilities/AuraDamageGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

void UAuraDamageGameplayAbility::CauseDamage(AActor* TargetActor)
{
	FGameplayEffectSpecHandle DamageSpecHande=MakeOutgoingGameplayEffectSpec(DamageEffectClass,1);
	
	for (auto DamageType:DamageTypes)
	{
		float Magnitude=DamageType.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHande,DamageType.Key,Magnitude);
	}
	
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*DamageSpecHande.Data.Get()
		,UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
	
	//获取能力组件
	
}
