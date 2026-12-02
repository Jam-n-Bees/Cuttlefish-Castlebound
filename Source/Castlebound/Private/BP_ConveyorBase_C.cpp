// Fill out your copyright notice in the Description page of Project Settings.


#include "BP_ConveyorBase_C.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ABP_ConveyorBase_C::ABP_ConveyorBase_C()
{
	//Using the variables we created to actually create the components
	Scronkle = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	//Sets the ArrowComponent as a child of the Collision box, so the arrow, and its relative vector,
	//transforms and changes with the whole asset. (E.g. rotating and fine tuning fans and cannons)
	ArrowComponent->SetupAttachment(Scronkle);
	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABP_ConveyorBase_C::BeginPlay()
{	//Setup the arrow component being a child and keeping the transforms!
	ArrowComponent->AttachToComponent(Scronkle, FAttachmentTransformRules::KeepWorldTransform);
	Super::BeginPlay();
	
}

// Called every frame
void ABP_ConveyorBase_C::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	//Setting up an Array that will store type "AActor"
	TArray<AActor*> OverlapActors;
	//This was used in testing and trying to get different things to work and I think it's vestigial
	//But again, unreal and jetbrains have been struggling with random stuff, I don't want to cause a random problem for no reason
	TArray<AActor*> OverlapCharacters;
	//Gets a list of overlapping actors from the collision box, and populates "OverlapActors" with them
	Scronkle->GetOverlappingActors(OverlapActors);
	//Stores the rotation of the ArrowComponent. Used in tests, defunct I think but I just want this to work so I'm not deleting anything
	FRotator ArrowRotation = ArrowComponent->GetComponentRotation();
	//This is the actual good one! Gets the vector of the direction that arrow is pointing in. (Normalized)
	FVector ArrowVector = UKismetMathLibrary::GetForwardVector(ArrowRotation);
	//Was used for debugging and testing
	FString VectorAsString = ArrowVector.ToString();
	
	//Checks if the actor is both enabled, and if Conveyor Behaviour is enabled
	if (ConveyorToggle && ActiveToggle)
	{
		//For each actor in OverlapActors, (here titlted 'Shloop')
		//(again, stuff I wrote when figuring it out and it accidentally became the main code)
		for(AActor* Shloop : OverlapActors)
		{
			//The Next 3 lines of code were used when I was initially trying to work with the arrow vectors.
			//They get the magnitude of each axis for the vector.
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.X);
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Z); 
			UE_LOG(LogTemp, Warning, TEXT("%f"), ArrowVector.Y);
			//And this is the actual conveyor mechanic!
			//The conveyor just adds an offset in each axis, multiplied by the move force variable.
			Shloop->AddActorWorldOffset(FVector((ArrowVector.X) * MoveForce, (ArrowVector.Y) * MoveForce, (ArrowVector.Z) * MoveForce),true);
		}
	}
	
	//Checks if the actor is both enabled, and if Fan Behaviour is enabled
	if (FanToggle && ActiveToggle)
	{
		
			//Iterating through array in a more traditional means.
			for (int i = 0; i < OverlapActors.Num(); i++)
			{	
				//This was me learning to cast in c++ for the first time!!!!
				//I'm so proud of this! It was kinda mind melting to figure out but it did the exact thing i needed.
				//This checks if the var we're currently checking in the array can cast to a ACharacter type. (Assigns it the name 'Pushable')
				if (ACharacter* Pushable = Cast<ACharacter>(OverlapActors[i]))
				{
					//Uses the built in "LaunchCharacter" function in ACharacter. And it uses al the individual arrow vectors, multiplied by move force, and just a bit further, are the Exponential variables! These are used as overides for the LaunchCharacter function.
					Pushable->LaunchCharacter(FVector((ArrowVector.X) * MoveForce, (ArrowVector.Y) * MoveForce, (ArrowVector.Z) * MoveForce), /*bXYOverride=*/!ExponentialHorizontal, /*bZOverride=*/!ExponentialVertical);
				}
				
			}
		
	}
}

