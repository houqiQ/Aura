// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AuraEnemy.h"

#include "AuraGameplayTags.h"
#include "AbitiySystem/AuraAbilitySystemLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "GameFramework/CharacterMovementComponent.h"

AAuraEnemy::AAuraEnemy()
{
	AbilitySystemComponent=CreateDefaultSubobject<UAuraAbilitySystemComponent>("AbilitySystemComponent");
	
	AbilitySystemComponent->SetIsReplicated(true);
	
	AttributeSet=CreateDefaultSubobject<UAuraAttributeSet>("AttributeSet");
	
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	HealthBar=CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent()); 
	
	HealthBar->SetIsReplicated(true); 
	
	bUseControllerRotationPitch=false;
	bUseControllerRotationRoll=false;
	bUseControllerRotationYaw=false;
	
	GetCharacterMovement()->bUseControllerDesiredRotation=true;
}

void AAuraEnemy::HighlightActor()
{
	bHighlighted=true;
	
	//GetMesh()->bRenderCustomDepth=true;
	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(250);
	
	Weapon->bRenderCustomDepth=true;
	Weapon->SetCustomDepthStencilValue(250);
	
}

void AAuraEnemy::UnHighlightActor()
{
	bHighlighted=false;
	//GetMesh()->bRenderCustomDepth=false;
	GetMesh()->SetRenderCustomDepth(false);
	Weapon->SetRenderCustomDepth(false);
	
}

void AAuraEnemy::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget=InCombatTarget;
	
}

AActor*  AAuraEnemy::GetCombatTarget_Implementation()
{
	return CombatTarget;
}


void AAuraEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	GetCharacterMovement()->MaxWalkSpeed=BaseWalkSpeed;
	InitAbilityActorInfo();
	if (HasAuthority())
	{
		UAuraAbilitySystemLibrary::GiveStartupAbilities(this,CharaterClass,AbilitySystemComponent);
	}
	
	UAuraAttributeSet*AuraAttributeSet=Cast<UAuraAttributeSet>(AttributeSet);
	if (UArueUserWidget* ArueUserWidget=Cast<UArueUserWidget>(HealthBar->GetUserWidgetObject()))
	{
		ArueUserWidget->SetWidgetController(this);
	}
	
	//绑定委托
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetHealthAttribute()).AddLambda(
	[this](const FOnAttributeChangeData& Data)
	{
		OnHealthChanged.Broadcast(Data.NewValue);
	}
	);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxHealthAttribute()).AddLambda(
	[this](const FOnAttributeChangeData& Data)
	{
		OnMaxHealthChanged.Broadcast(Data.NewValue);
	}
	);
	//当特定的游戏标签被添加或移除时触发
	AbilitySystemComponent->RegisterGameplayTagEvent(FAuraGameplayTags::Get().Effects_HitReact,EGameplayTagEventType::NewOrRemoved)
	.AddUObject(this,&AAuraEnemy::HitReactTagChanged);
	
	//因为客户端的数据慢，所有加了一个一秒延迟
	FTimerHandle TmpHandle;
	GetWorld()->GetTimerManager().SetTimer(TmpHandle, [this, AuraAttributeSet]()
	{
		//这个是初始化 UI
		OnHealthChanged.Broadcast(AuraAttributeSet->GetHealth());
		OnMaxHealthChanged.Broadcast(AuraAttributeSet->GetMaxHealth());
	}, 1.0f, false);
	
	
	
	/*OnHealthChanged.Broadcast(AuraAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(AuraAttributeSet->GetMaxHealth());*/
	
	
}

void AAuraEnemy::InitAbilityActorInfo()
{
	Super::InitAbilityActorInfo();
	//设置能力组件的拥有者
	AbilitySystemComponent->InitAbilityActorInfo(this,this);
	Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
	
	
	
	/*
	 if (HasAuthority())
	{
		InitializeDefaultAttributes();
	}
	*/
	UAuraAbilitySystemLibrary::InitializeDefaultAttributes(this,CharaterClass,Level,AbilitySystemComponent);
	
}

int32 AAuraEnemy::GetLevel()
{
	return Level;
}

void AAuraEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting=NewCount>0;
	GetCharacterMovement()->MaxWalkSpeed=bHitReacting?0:BaseWalkSpeed;
	
	
	//服务器和客户端都会调用 但AI控制器在客户端并不有效
	if (AuraAIController)
	AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"),bHitReacting);
}

void AAuraEnemy::Die()
{
	SetLifeSpan(5);
	Super::Die();
}

void AAuraEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (!HasAuthority())return;
		
	AuraAIController=Cast<AAuraAIController>(NewController);	
	
	//初始化 黑板
	AuraAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	//运行行为树
	AuraAIController->RunBehaviorTree(BehaviorTree);
	
	//初始化受击
	AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"),false);
	
	//  设置是否是远程                                                                                           判断职业
	AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"),CharaterClass!=ECharacterClass::Warrior);
	
}
