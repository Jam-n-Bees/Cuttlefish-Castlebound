// Fill out your copyright notice in the Description page of Project Settings.


#include "BP_ConveyorBase_C.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ABP_ConveyorBase_C::ABP_ConveyorBase_C()
{
	Scronkle = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABP_ConveyorBase_C::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABP_ConveyorBase_C::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	TArray<AActor*> Overlappers;
	Scronkle->GetOverlappingActors(Overlappers);
	FRotator ArrowRotation = ArrowComponent->GetComponentRotation();
	FVector ArrowVector = UKismetMathLibrary::GetForwardVector(ArrowRotation);
	FString VectorAsString = ArrowVector.ToString();
	for(AActor* Shloop : Overlappers)
	{
		UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.X);
		UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Z); 
		UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Y);
		Shloop->AddActorWorldOffset(FVector((ArrowVector.X) * MoveForce, (ArrowVector.Y) * MoveForce, (ArrowVector.Z) * MoveForce),true);
	}

}

