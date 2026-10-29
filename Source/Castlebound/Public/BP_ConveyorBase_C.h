// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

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
	UPROPERTY(EditDefaultsOnly, Category = "Components") 
	class UBoxComponent* Scronkle;
	UPROPERTY(EditDefaultsOnly, Category = "Components") 
	class UArrowComponent* ArrowComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite) 
	float MoveForce;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool FanToggle;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ConveyorToggle;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ExponentialVertical;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool ExponentialHorizontal;
	
	
	
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	
	virtual void Tick(float DeltaTime) override;
	
	
	
private:

	
};
