// Fill out your copyright notice in the Description page of Project Settings.


#include "EndBox.h"

#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEndBox::AEndBox()
{
	EndBoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = EndBoxCollider;
	EndBoxCollider->InitBoxExtent(FVector(50.0f, 50.0f, 50.0f));
	EndBoxCollider->SetCollisionProfileName(TEXT("Trigger"));
	

	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEndBox::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AEndBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	TArray<AActor*> OverlapActors;
	EndBoxCollider->GetOverlappingActors(OverlapActors);
	if (OverlapActors.Num() == 2 && !LevelToLoad.IsNull()) //if more than 2 actors overlap the box + null check for level
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), LevelToLoad); //load level configured in-engine
	}
}