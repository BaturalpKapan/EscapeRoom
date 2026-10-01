// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DoorComponent.generated.h"


class UStaticMeshComponent;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ESCAPEROOM_API UDoorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDoorComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UFUNCTION(BlueprintCallable, Category = "Door")
	void OpenDoor();

	UFUNCTION(BlueprintCallable, Category = "Door")
	void CloseDoor();
private:
	FRotator ClosedRotation = FRotator::ZeroRotator;
	float OpeningDuration = 2.0f;
	float ElapsedTime = 0.0f;
	float ElapsedTimeC = 0.0f;
	float OpeningDelay = 2.0f;
	float ClosingDelay = 2.0f;
	bool doorOpen = false;
	bool doorClose = false;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> DoorMesh = nullptr;
};
