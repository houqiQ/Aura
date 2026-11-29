// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "Engine/DataAsset.h"
#include "CharaterClassInfo.generated.h"

/**
 *  数据资产
 *  用来储存所用有相关角色职业的数据
 */

UENUM(BlueprintType)//它能作为蓝图类型
enum class  ECharacterClass:uint8
{
	//魔法师
	Elementalist,
	//战士
	Warrior,
	//游侠
	Ranger,
	 
};

USTRUCT(BlueprintType)
struct FCharacterClassDefaultInfo//职业的基础
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly,Category="Class Defaults")
	TSubclassOf<UGameplayEffect>PrimaryAttributes;//主属性
	
	UPROPERTY(EditDefaultsOnly,Category="Class Defaults")
	TArray<TSubclassOf<UGameplayAbility>>StartupAbilities;//默认的能力
};
UCLASS()
class AURA_API UCharaterClassInfo : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly,Category="Common Class Defaults")
	TSubclassOf<UGameplayEffect>SecondaryAttributes;//
	
	UPROPERTY(EditDefaultsOnly,Category="Common Class Defaults")
	TSubclassOf<UGameplayEffect>VitalAttributes;//
	UPROPERTY(EditDefaultsOnly,Category="Charater Class Defaults")
	TMap<ECharacterClass,FCharacterClassDefaultInfo>CharacterClassInformation;
	
	//返回角色默认信息的结构体
	FCharacterClassDefaultInfo GetCharacterClassInformation(ECharacterClass CharacterClass);
	
	UPROPERTY(EditDefaultsOnly,Category="Charater Class Defaults")
	TArray<TSubclassOf<UGameplayAbility>>CommonAbilities;
	
	//伤害系数表（ 例如每点有效护甲能减免0.3%的伤害 的0.3%）
	UPROPERTY(EditDefaultsOnly,Category="Charater Class Defaults|Damage")
	TObjectPtr<UCurveTable>DamageCalculationCoefficient;
};
