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

	DoorMesh = GetOwner()->FindComponentByClass<UStaticMeshComponent>();

	if (DoorMesh)
	{
		ClosedRotation = DoorMesh->GetRelativeRotation();
	}
	// ...
	
}
void UDoorComponent::OpenDoor() {
	doorOpen = true;
}

void UDoorComponent::CloseDoor() {
	doorClose = true;
}

// Called every frame
void UDoorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
		if (!DoorMesh){
			return;
		}
		if (doorOpen == true) {
			ElapsedTime += DeltaTime;

			float Progress = FMath::Clamp((ElapsedTime) / OpeningDuration, 0.0f, 1.0f);

			FRotator NewRotation = ClosedRotation;
			NewRotation.Yaw += 90 * Progress;

			DoorMesh->SetRelativeRotation(NewRotation);
			if (Progress >= 1.0f) {
				ElapsedTime = -0.01f;
				Progress = 0.0f;
				ElapsedTimeC = 0.0f;
				doorOpen = false;
			}
		}
		if(doorClose == true) {
			ElapsedTimeC += DeltaTime;

			float ProgressC = FMath::Clamp((ElapsedTimeC) / OpeningDuration, 0.0f, 1.0f);
			FRotator NewRotationC = ClosedRotation;
			NewRotationC.Yaw += 90 * (1.0f - ProgressC);

			DoorMesh->SetRelativeRotation(NewRotationC);
			if (ProgressC >= 1) {
				ElapsedTime = 0.0f;
				ProgressC = 0.0f;
				doorClose = false;
			}
			
		}
	// ...
}

