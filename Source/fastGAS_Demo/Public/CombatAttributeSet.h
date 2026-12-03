// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "CombatAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UCombatAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UCombatAttributeSet();

	void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// 1. 体力（Health）
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, Health);

	// 2. 最大体力（MaxHealth）
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, MaxHealth);

	// 3. 体幹値（Posture）
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	FGameplayAttributeData Posture;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, Posture);

	// 4. 最大体幹値（MaxPosture）
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	FGameplayAttributeData MaxPosture;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, MaxPosture);

	// 5. 移動速度（MoveSpeed）
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Movement")
	FGameplayAttributeData MoveSpeed;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, MoveSpeed);

	// 6. ゲージ本数
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stock")
	FGameplayAttributeData RemainingStocks;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, RemainingStocks);

	// 7. 最大ゲージ本数
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stock")
	FGameplayAttributeData MaxStocks;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, MaxStocks);

	// 8. 弾き時の相手に返す体幹ダメージの割合
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	FGameplayAttributeData ParryReflectRatio;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, ParryReflectRatio);
};
