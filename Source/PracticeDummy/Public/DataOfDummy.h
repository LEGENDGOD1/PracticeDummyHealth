// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataOfDummy.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PRACTICEDUMMY_API UDataOfDummy : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")

	float MaxHealth = 400.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	
	float RegenRate = 0.0f;
};
