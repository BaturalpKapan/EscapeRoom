// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorComponent.h"
#include "GameFramework/Actor.h"
#include "Math/UnrealMathUtility.h"

// Sets default values for this component's properties
UDoorComponent::UDoorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UDoorComponent::BeginPlay()
{
	Super::BeginPlay();

	ClosedRotation = GetOwner()->GetActorRotation();
	// ...
	
}


// Called every frame
void UDoorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
		if (ElapsedTime >= 0.0f) {
			ElapsedTime += DeltaTime;
			if (ElapsedTime < OpeningDelay) {
				return;

			}
			float Progress = FMath::Clamp((ElapsedTime - OpeningDelay) / OpeningDuration, 0.0f, 1.0f);

			FRotator NewRotation = ClosedRotation;
			NewRotation.Yaw += 90 * Progress;

			GetOwner()->SetActorRotation(NewRotation);
			if (Progress >= 1.0f) {
				ElapsedTime = -0.01f;
				Progress = 0.0f;
				ElapsedTimeC = 0.0f;
			}
		}
		else {
			ElapsedTimeC += DeltaTime;
			if (ElapsedTimeC < ClosingDelay) {
				return;
			}
			float ProgressC = FMath::Clamp((ElapsedTimeC - ClosingDelay) / OpeningDuration, 0.0f, 1.0f);
			FRotator NewRotationC = ClosedRotation;
			NewRotationC.Yaw += 90 * (1.0f - ProgressC);

			GetOwner()->SetActorRotation(NewRotationC);
			if (ProgressC >= 1) {
				ElapsedTime = 0.0f;
				ProgressC = 0.0f;
			}
			
		}
	// ...
}

