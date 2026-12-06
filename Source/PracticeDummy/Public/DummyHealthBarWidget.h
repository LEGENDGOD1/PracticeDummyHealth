// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DummyHealthBarWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class PRACTICEDUMMY_API UDummyHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DamageText;

	FTimerHandle HideDamageTimerHandle;

	void HideDamageText();

public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateHealthDisplay(float CurrentHealth, float MaxHealth, float DamageDealt = 0.0f);
};