// Fill out your copyright notice in the Description page of Project Settings.


#include "AuraGameplayTags.h"

#include "GameplayTagsManager.h"

FAuraGameplayTags& FAuraGameplayTags::Get()
{
	
	if (GameplayTags.Attributes_Secondary_Armor.IsValid() == false)
	{
		InitializeNativeTags();
		// 如果无效，重新去请求标签
		GameplayTags.Attributes_Secondary_Armor = FGameplayTag::RequestGameplayTag(FName("Attributes.Secondary.Armor"));
		// ... 其他所有标签 ...
	}
	return GameplayTags;
}

void FAuraGameplayTags::InitializeNativeTags()
{    //护甲                                                 //标签名字                           //标签提示
	GameplayTags.Attributes_Secondary_Armor=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.Armor"),FString("减少受到的伤害，提升格挡几率。"));
	//护甲穿透
	GameplayTags.Attributes_Secondary_ArmorPenetration=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ArmorPenetration"),FString("忽略敌方护甲的百分比，提高暴击几率。"));
	//格挡率
	GameplayTags.Attributes_Secondary_BlockChance=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.BlockChance"),FString("有机会减少受到伤害的一半。"));
	//暴击率
	GameplayTags.Attributes_Secondary_CriticalHitChance=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitChance"),FString("有几率使伤害翻倍，并额外获得暴击加成。"));
	//暴击伤害
	GameplayTags.Attributes_Secondary_CriticalHitDamage=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitDamage"),FString("当暴击时会增加额外伤害。"));
	//暴击抗性
	GameplayTags.Attributes_Secondary_CriticalHitResistance=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitResistance"),FString("降低被敌方攻击时的暴击几率。"));
	//生命回复
	GameplayTags.Attributes_Secondary_HealthRegeneration=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.HealthRegeneration"),FString("每秒的生命回复数量。"));
	//魔力回复
	GameplayTags.Attributes_Secondary_ManaRegeneration=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ManaRegeneration"),FString("每秒的魔力回复数量。"));
	//最大生命值
	GameplayTags.Attributes_Secondary_MaxHealth=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxHealth"),FString("最大生命值。"));
	//最大魔力值
	GameplayTags.Attributes_Secondary_MaxMana=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxMana"),FString("最大魔力值。"));
	
	//力量
	GameplayTags.Attributes_Primary_Strength=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Strength"),FString("增加物理伤害。"));
	//智力
	GameplayTags.Attributes_Primary_Intelligence=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Intelligence"),FString("增加魔法伤害。"));
	//韧性
	GameplayTags.Attributes_Primary_Resilience=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Resilience"),FString("增加护甲和护甲穿透。"));
	//活力
	GameplayTags.Attributes_Primary_Vigor=UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Vigor"),FString("增加生命值。"));
	
	//火焰抗性
	GameplayTags.Attributes_Resistance_Fire=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Attributes.Resistance.Fire"),FString("火焰抗性。"));
	//闪电抗性
	GameplayTags.Attributes_Resistance_Lightning=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Attributes.Resistance.Lightning"),FString("闪电抗性。"));
	//奥术抗性
	GameplayTags.Attributes_Resistance_Arcane=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Attributes.Resistance.Arcane"),FString("奥术抗性。"));
	//物理抗性
	GameplayTags.Attributes_Resistance_Physical=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Attributes.Resistance.Physical"),FString("物理抗性。"));
	
	//输入标签
	
	
	//左鼠标
	GameplayTags.InputTag_LMB=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.LMB"),FString("输入标签---左鼠标"));
	
	//右鼠标
	GameplayTags.InputTag_RMB=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.RMB"),FString("输入标签---右鼠标"));
	
	//按键1
	GameplayTags.InputTag_1=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.1"),FString("输入标签---按键1"));
	//按键2
	GameplayTags.InputTag_2=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.2"),FString("输入标签---按键2"));
	//按键3
	GameplayTags.InputTag_3=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.3"),FString("输入标签---按键3"));
	//按键4
	GameplayTags.InputTag_4=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("InputTag.4"),FString("输入标签---按键4"));
	
	
	GameplayTags.Damage=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Damage"),FString("伤害。"));
	
	
	GameplayTags.Effects_HitReact=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Effects.HitReact"),FString("受到攻击"));
	
	
	//伤害类型
	
	GameplayTags.Damage_Fire=UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Damage.Fire"),FString("火系伤害"));
	GameplayTags.Damage_Lightning=UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Damage.Lightning"),FString("闪电伤害"));
	GameplayTags.Damage_Arcane=UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Damage.Arcane"),FString("奥术伤害"));
	GameplayTags.Damage_Physical=UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Damage.Physical"),FString("物理伤害"));
	
	GameplayTags.DamageTypesToResistance.Add(GameplayTags.Damage_Fire,GameplayTags.Attributes_Resistance_Fire);
	GameplayTags.DamageTypesToResistance.Add(GameplayTags.Damage_Lightning,GameplayTags.Attributes_Resistance_Lightning);
	GameplayTags.DamageTypesToResistance.Add(GameplayTags.Damage_Arcane,GameplayTags.Attributes_Resistance_Arcane);
	GameplayTags.DamageTypesToResistance.Add(GameplayTags.Damage_Physical,GameplayTags.Attributes_Resistance_Physical);

	//攻击类型
	GameplayTags.Abilities_Attack=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Abilities.Attack"),FString("攻击技能标签"));
	
	//这些标签用于插槽并于攻击蒙太奇直接相关
	GameplayTags.Montage_Attack_Weapon=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Montage.Attack.Weapon"),FString("武器攻击"));
	
	GameplayTags.Montage_Attack_RightHand=
		UGameplayTagsManager::Get().AddNativeGameplayTag
	(FName("Montage.Attack.RightHand"),FString("右手攻击"));
	
	GameplayTags.Montage_Attack_LeftHand=
	UGameplayTagsManager::Get().AddNativeGameplayTag
(FName("Montage.Attack.LeftHand"),FString("左手攻击"));
	
}

FAuraGameplayTags FAuraGameplayTags::GameplayTags;
