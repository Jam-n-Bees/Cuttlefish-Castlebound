// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EndBox.generated.h"

UCLASS()
class CASTLEBOUND_API AEndBox : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEndBox();
	UPROPERTY(EditDefaultsOnly, Category = "Components") 
	class UBoxComponent* EndBoxCollider;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Loading")
	TSoftObjectPtr<UWorld> LevelToLoad; //level to be later loaded when the player beats the level (should be end screen level)

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
