// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "EnumButtonList.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BP_ConveyorBase_C.generated.h"

UCLASS()
class CASTLEBOUND_API ABP_ConveyorBase_C : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABP_ConveyorBase_C();
	
	//This is the collision box that detects the players
	//It's called "Scronkle" because I was struggling to understand all the words that are almost the same
	//but mean different things. And then it became a main part of the code I don't want to change
	//because I'm scared it will break
	UPROPERTY(EditDefaultsOnly, Category = "Components") 
	class UBoxComponent* Scronkle;
	//This is an ArrowComponent! We use this to determine direction of the conveyor/fan,
	//which in turn lets us get a vector that will be used for forces enacted on the player
	UPROPERTY(EditDefaultsOnly, Category = "Components") 
	class UArrowComponent* ArrowComponent;
	//Float that will determine the speed/strength of a conveyor/fan
	UPROPERTY(EditAnywhere,BlueprintReadWrite) 
	float MoveForce;
	//Dictates whether the "Fan" behavior is enabled
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool FanToggle;
	//Dictates whether the "Conveyor" behavior is enabled
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ConveyorToggle;
	
	//The following two variables dictate a few different behaviors of the conveyors
	//If the variable is disabled, while in the collision box, the player will be unable to
	//influence the character in that specific axis.
	//E.G. If the player enters a vertical fan with "Exponential Horizontal" disabled,
	//They will be unable to move left or right while in the box.
	//Additionally for fans, it dictates the type of impulse. If a vertical fan has Exponential Vertical enabled,
	//then the fan will repeatedly add to the vertical velocity, resulting in a smoother, more organic fan mechanic.
	//However with this disabled, the player will move at a constant speed. 
	//If the move force is set high, this can make the fan be used as a cannon.
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ExponentialVertical;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ExponentialHorizontal;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	//Fully enables or disables the conveyor/fan
	bool ActiveToggle;
	//Data Asset var that is used for storing and reading buttons pressed in a stage
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TObjectPtr<UDataAsset> SwitchList;
	//Uses a custom Enum to determine which of the big list of buttons this particular asset will listen to
	//It has the stupid name of "EnumEnumButtonList" because I was losing my patience trying to figure out why parts weren't working
	//And now everything is built and I'm terrified of changing it!
	//Better not ruin what's working a week before submission.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Which Button Bool will this read?")
	EnumEnumButtonList ButtonList;
	
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	
	virtual void Tick(float DeltaTime) override;
	
	
	
private:

	
};
