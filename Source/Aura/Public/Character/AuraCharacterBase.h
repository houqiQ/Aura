// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "AbitiySystem/AuraAbilitySystemComponent.h"
#include "AbitiySystem/AuraAttributeSet.h"
#include "GameFramework/Character.h"
#include "Interaction/CombatInterface.h"
#include "AuraCharacterBase.generated.h"

UCLASS()//,public IAbilitySystemInterface
class AURA_API AAuraCharacterBase : public ACharacter ,public IAbilitySystemInterface ,public ICombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAuraCharacterBase();
	
	//攻击的蒙太奇数组
	UPROPERTY(EditAnywhere,Category="Combat")
	TArray<FTaggedMontage> AttachedMontages;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY(EditAnywhere,Category="Combat")
	TObjectPtr<USkeletalMeshComponent> Weapon;
	//武器上插槽的名称 用于区分 （这个插槽是用于攻击）
	UPROPERTY(EditAnywhere,Category="Combat")
	FName WeaponTipSocketName;
	
	//左手插槽的名称 用于区分 （这个插槽是用于攻击）
	UPROPERTY(EditAnywhere,Category="Combat")
	FName LeftHandSocketName;
	
	//右手插槽的名称 用于区分 （这个插槽是用于攻击）
	UPROPERTY(EditAnywhere,Category="Combat")
	FName RightHandSocketName;
	
	
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const{return AttributeSet;};
	
	virtual void InitAbilityActorInfo() ;
	
	UPROPERTY(BlueprintReadOnly,EditAnywhere,Category="Attributes")
	TSubclassOf<UGameplayEffect>DefaultPrimaryAttributeSet;//主属性 用于赋值的
	
	UPROPERTY(BlueprintReadOnly,EditAnywhere,Category="Attributes")
	TSubclassOf<UGameplayEffect>DefaultSecondaryAttributeSet;//副属性 用于赋值的 （副属性是基于主属性的  主属性一变化 副属性也要变化 所有 是无限效果）
	
	UPROPERTY(BlueprintReadOnly,EditAnywhere,Category="Attributes")
	TSubclassOf<UGameplayEffect>DefaultSVitalAttributeSet;//生命值 之类的
	
	void InitializePrimaryAttributes();
	
	void InitializeSecondaryAttributes();
	
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass,float Level);
	
	
	void InitializeDefaultAttributes();
	
	
	UPROPERTY(EditAnywhere,Category="Abilities")
	TArray<TSubclassOf<UGameplayAbility>>StartupAbilities;//技能数组
	
	
	void AddCharacterAbilities();//添加技能（只应该服务器添加）
	
	UPROPERTY(EditAnywhere,Category="Combat")
	float BaseWalkSpeed;
	
	
	/*战斗接口*/
	
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;
	//死亡
	virtual void Die() override;
	
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag) override;
	//是否死亡
	virtual bool IsDead_Implementation() override;
	//返回主人
	virtual AActor* GetAvActor_Implementation() override;
	
	virtual TArray<FTaggedMontage> GetTaggedMontages_Implementation() override;
	
	
	/*战斗接口结束*/
	
	
	UPROPERTY(EditAnywhere,Category="Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;
	//死亡(组播)
	UFUNCTION(NetMulticast,Reliable)
	virtual void MulticastHandleDeath();
	//实现溶解效果
	void Dissolve();
	//开始溶解时间轴 (蓝图可实现 C++中不实现) UMaterialInstanceDynamic 这个是动态材质实例的类型  （）
	UFUNCTION(BlueprintImplementableEvent)
	void StartDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	
	UFUNCTION(BlueprintImplementableEvent)
	void StartWeaponDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	
	//死亡后的溶解效果  UMaterialInterface 这个是材质的抽象类 (到时候会基于这个材质实例创造一个动态材质实例)
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UMaterialInterface> DissolveMaterialInstance;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UMaterialInterface> WeaponDissolveMaterialInstance;
	//死亡后的溶解效果结束
	
	//是否死亡
	bool bDead = false;
};
