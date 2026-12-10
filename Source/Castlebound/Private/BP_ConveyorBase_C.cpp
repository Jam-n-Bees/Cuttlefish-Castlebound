// Fill out your copyright notice in the Description page of Project Settings.


#include "BP_ConveyorBase_C.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ABP_ConveyorBase_C::ABP_ConveyorBase_C()
{

	Scronkle = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->SetupAttachment(Scronkle);
	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABP_ConveyorBase_C::BeginPlay()
{
	ArrowComponent->AttachToComponent(Scronkle, FAttachmentTransformRules::KeepWorldTransform);
	Super::BeginPlay();
	
}

// Called every frame
void ABP_ConveyorBase_C::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	TArray<AActor*> OverlapActors;
	TArray<AActor*> OverlapCharacters;
	Scronkle->GetOverlappingActors(OverlapActors);
	FRotator ArrowRotation = ArrowComponent->GetComponentRotation();
	FVector ArrowVector = UKismetMathLibrary::GetForwardVector(ArrowRotation);
	FString VectorAsString = ArrowVector.ToString();
	if (ConveyorToggle && ActiveToggle)
	{
		for(AActor* Shloop : OverlapActors)
		{
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.X);
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Z); 
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Y);
			Shloop->AddActorWorldOffset(FVector((ArrowVector.X) * MoveForce, (ArrowVector.Y) * MoveForce, (ArrowVector.Z) * MoveForce),true);
		}
	}
	
	if (FanToggle && ActiveToggle)
	{
		

			for (int i = 0; i < OverlapActors.Num(); i++)
			{	if (ACharacter* Pushable = Cast<ACharacter>(OverlapActors[i]))
				Pushable->LaunchCharacter(FVector((ArrowVector.X) * MoveForce, (ArrowVector.Y) * MoveForce, (ArrowVector.Z) * MoveForce), /*bXYOverride=*/!ExponentialHorizontal, /*bZOverride=*/!ExponentialVertical);
			}
		
	}
}

