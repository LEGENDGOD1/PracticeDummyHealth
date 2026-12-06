// Fill out your copyright notice in the Description page of Project Settings.

#include "DummyHealthBarWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UDummyHealthBarWidget::UpdateHealthDisplay(float CurrentHealth, float MaxHealth, float DamageDealt)
{
	const float Percent = (MaxHealth > 0.0f) ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f;

	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
	}

	if (HealthText)
	{
		const FString FormattedHP = FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth);
		HealthText->SetText(FText::FromString(FormattedHP));
	}

	if (DamageText && DamageDealt > 0.0f)
	{
		const FString FormattedDmg = FString::Printf(TEXT("-%.0f"), DamageDealt);
		DamageText->SetText(FText::FromString(FormattedDmg));
		DamageText->SetVisibility(ESlateVisibility::HitTestInvisible);

		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				HideDamageTimerHandle,
				this,
				&UDummyHealthBarWidget::HideDamageText,
				0.8f,
				false
			);
		}
	}
}

void UDummyHealthBarWidget::HideDamageText()
{
	if (DamageText)
	{
		DamageText->SetVisibility(ESlateVisibility::Hidden);
	}
}