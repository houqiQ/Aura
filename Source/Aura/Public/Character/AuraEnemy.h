// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbitiySystem/Data/CharaterClassInfo.h"
#include "AI/AuraAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Character/AuraCharacterBase.h"
#include "Components/WidgetComponent.h"
#include "Interaction/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "AuraEnemy.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API AAuraEnemy : public AAuraCharacterBase,public IEnemyInterface
{
	GENERATED_BODY()
public:
	
	AAuraEnemy();
	
	/*  IEnemyInterface 重写的函数  */
	//高亮
	UFUNCTION(Blueprintable)
	virtual  void HighlightActor() override;
	//取消高亮
	UFUNCTION(Blueprintable)
	virtual void UnHighlightActor() override;
	//设置战斗目标   又能被蓝图调用和重写
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override;
	//获取战斗目标   又能被蓝图调用和重写
	virtual AActor* GetCombatTarget_Implementation() override;
	
	
	/*  IEnemyInterface 重写的函数  */
	
	UPROPERTY(BlueprintReadOnly)
	bool bHighlighted=false;
	
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
	
	//等级
	UPROPERTY(BlueprintReadOnly,EditAnywhere,Category="CharaterClassDefaults")
	int32 Level=1;
	
	//职业
	UPROPERTY(BlueprintReadOnly,EditAnywhere,Category="CharaterClassDefaults")
	ECharacterClass CharaterClass=ECharacterClass::Warrior;
	
	/*   CombatInterface 接口*/
	virtual int32 GetLevel() override;
	
	/*  End CombatInterface 接口*/
	
	//血量显示
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;
	
	
	UPROPERTY(BlueprintAssignable)//BlueprintAssignable 这个是蓝图可赋值
	FOnHealtChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable)//BlueprintAssignable 这个是蓝图可赋值
	FOnMaxHealtChangedSignature OnMaxHealthChanged;

	//这个是当HitReact这个标签被添加或移除时 调用 （这个是回调函数）
	UFUNCTION()
	void HitReactTagChanged(const FGameplayTag CallbackTag,int32 NewCount);
	
	//是否受到攻击
	UPROPERTY(BlueprintReadOnly,Category="Combat")
	bool bHitReacting=false;
	
	UPROPERTY(BlueprintReadOnly,Category="Combat")
	float LifeSpan=5;
	
	
	virtual void Die() override;
	
	//行为树
	UPROPERTY(EditAnywhere,Category="AI")	
	TObjectPtr<UBehaviorTree>BehaviorTree;
	//AI控制器
	UPROPERTY()
	TObjectPtr<AAuraAIController> AuraAIController;
	
	virtual void PossessedBy(AController* NewController) override;
	
	//战斗目标
	UPROPERTY(BlueprintReadWrite,Category="Combat")
	TObjectPtr<AActor>CombatTarget;
};
