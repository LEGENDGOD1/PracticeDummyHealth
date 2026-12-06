// Fill out your copyright notice in the Description page of Project Settings.


#include "DummyItself.h"
#include "HealthComponent.h"
#include "DataOfDummy.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "DummyHealthBarWidget.h"

// Sets default values
ADummyItself::ADummyItself()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DummyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Training Dummy"));
	RootComponent = DummyMesh;
	
	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HP"));

	HealthWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));

	HealthWidgetComp->SetupAttachment(RootComponent);

	HealthWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);

	HealthWidgetComp->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));
}

// Called when the game starts or when spawned
void ADummyItself::BeginPlay()
{
	Super::BeginPlay();
	
	if (StatsData && HealthComp)
	{
		HealthComp->SetupHealth(StatsData->MaxHealth, StatsData->RegenRate);

	}

	if (HealthWidgetComp && HealthComp)
	{
		UDummyHealthBarWidget* HealthWidget = Cast<UDummyHealthBarWidget>(HealthWidgetComp->GetUserWidgetObject());
		if (HealthWidget)
		{
			HealthWidget->UpdateHealthDisplay(HealthComp->GetCurrentHealth(), HealthComp->GetMaxHealth(), 0.0f);
		}
	}
}

void ADummyItself::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HealthComp && HealthWidgetComp && HealthComp->IsRegenerating())
	{
		if (UDummyHealthBarWidget* HealthWidget = Cast<UDummyHealthBarWidget>(HealthWidgetComp->GetUserWidgetObject()))
		{
			HealthWidget->UpdateHealthDisplay(HealthComp->GetCurrentHealth(), HealthComp->GetMaxHealth(), 0.0f);
		}
	}
}

float ADummyItself::TakeDamage(float DamageAmount,
	struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator,
	AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (HealthComp && ActualDamage > 0.0f)
	{
		HealthComp->ApplyDamage(ActualDamage);

		UDummyHealthBarWidget* HealthWidget = Cast<UDummyHealthBarWidget>(HealthWidgetComp->GetUserWidgetObject());

			if (HealthWidget)
			{
				HealthWidget->UpdateHealthDisplay(HealthComp->GetCurrentHealth(), HealthComp->GetMaxHealth(), ActualDamage);
			}
	}
	return ActualDamage;
}

