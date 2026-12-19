// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"
//蒙太奇和游戏玩法标签关联起来f
USTRUCT(BlueprintType)
struct FTaggedMontage
{
	GENERATED_BODY()
	
	//蒙太奇
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UAnimMontage* Montage=nullptr;
	
	//蒙太奇游戏玩法标签关
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag MontageTag;
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI,BlueprintType)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AURA_API ICombatInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	//获取等级
	virtual int32 GetLevel();
	
	//返回插槽的位置  （用处1 返回武器上插槽位置 用于火球的生成位置）（现在出现了没有武器的情况所有添加了参数标签）
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	FVector GetCombatSocketLocation(const FGameplayTag& MontageTag);
	
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable)
	void UpdateFacingTarget(const FVector& Target);
	
	//返回受击的蒙太奇
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	UAnimMontage* GetHitReactMontage();
	
	//
	virtual void Die()=0;
	
	//是否死亡
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	bool IsDead();
	
	//返回主人
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	AActor* GetAvActor();
	
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	TArray<FTaggedMontage> GetTaggedMontages();
	
};
