// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	// ...

}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bHpRegenerating && !IsDead())
	{
		RegenHealth(DeltaTime);
	}
	// ...
}

//Checks if Entity is dead
bool UHealthComponent::IsDead() const
{
	if (CurrentHealth <= 0.0f)
	{
		return true;
	}
	return false;
}

//Decides when Regen Happens and how much, and clamps it
bool UHealthComponent::RegenHealth(float DeltaTime)
{
	if (DeltaTime <= 0.0f || CurrentHealth >= MaxHealth || IsDead())
	{
		return false;
	}

	//Here I added statusEffect to remind my futureself that I am thinking of scaling it with status effects like buffs and debuff related to health
	if (CurrentHealth < MaxHealth && CurrentStatusEffect == EHealthStatusEffects::None && bHpRegenerating == true)
	{
		CurrentHealth = FMath::Clamp(CurrentHealth + (RegenRate * DeltaTime), 0.0f, MaxHealth);
		if (CurrentHealth >= MaxHealth)
		{
			ClearHealthRegen();
		}
		return true;
	}
	return false;
}

void UHealthComponent::GrantHpRegen(float RegenDuration)
{
	if (RegenDuration <= 0.0f || IsDead() || CurrentHealth >= MaxHealth)
	{
		return;
	}

	if (CurrentHealth < MaxHealth)
	{
		bHpRegenerating = true;
	}
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			HpIsregen,
			this,
			&UHealthComponent::ClearHealthRegen,
			RegenDuration,
			false
		);
	}
}

void UHealthComponent::ClearHealthRegen()
{
	bHpRegenerating = false;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HpIsregen);
	}
}

float UHealthComponent::GetHealthPercent() const
{
	if (MaxHealth <= 0.0f)
	{
		return 0.0f;
	}
	return CurrentHealth / MaxHealth;
}

bool UHealthComponent::ApplyDamage(float Dmg)
{
	if (Dmg <= 0.0f || CurrentHealth <= 0.0f)
	{
		return false;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - Dmg, 0.0f, MaxHealth);
	GrantHpRegen(30.0f); // This starts regeneration for up to 30s (stops early when full)
	return true;
}

void UHealthComponent::SetupHealth(float NewMaxHealth, float NewRegenRate)
{
	if (NewMaxHealth > 0.0f)
	{
		MaxHealth = NewMaxHealth;
		CurrentHealth = MaxHealth;
	}

	if (NewRegenRate >= 0.0f)
	{
		RegenRate = NewRegenRate;
	}
}