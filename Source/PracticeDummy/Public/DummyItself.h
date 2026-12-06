// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/WidgetComponent.h"
#include "DummyItself.generated.h"

class UStaticMeshComponent;
class UHealthComponent;
class UDataOfDummy;

UCLASS()
class PRACTICEDUMMY_API ADummyItself : public AActor
{
	GENERATED_BODY()
	
public:	
	
	ADummyItself();

	// tHIS is Unreal's built-in damage receiver: the engine calls this automatically whenever anything deals damage to this actor
	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator,
		AActor* DamageCauser
	) override;

protected:
	virtual void BeginPlay() override;

	// This Holds the 3D static mesh of the training dummy so it is visible and solid in the level
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DummyMesh;

	//Uses UHealthComponent so the dummy tracks CurrentHealth, MaxHealth, and regen
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWidgetComponent> HealthWidgetComp;

	// Slot in the Details panel where I can assign the DataOfDummy asset (e.g = DA_Dummy_Tier1) before hitting Play
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	TObjectPtr<UDataOfDummy> StatsData;

	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
