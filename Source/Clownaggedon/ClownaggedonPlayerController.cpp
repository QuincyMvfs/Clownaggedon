// Fill out your copyright notice in the Description page of Project Settings.


#include "ClownaggedonPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"

class UEnhancedInputLocalPlayerSubsystem;

AClownaggedonPlayerController::AClownaggedonPlayerController()
{
	
}

void AClownaggedonPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void AClownaggedonPlayerController::BeginPlay()
{
	Super::BeginPlay();
	

	UE_LOG(LogTemp, Warning, TEXT("hello??"));

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
	
	SetupInputComponent();
}

void AClownaggedonPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AClownaggedonPlayerController::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AClownaggedonPlayerController::Look);
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AClownaggedonPlayerController::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AClownaggedonPlayerController::StopJumping);
	}
	else { UE_LOG(LogTemp, Error, TEXT("Failed to find an Enhanced Input Component!")); }
}

void AClownaggedonPlayerController::Move(const FInputActionValue& Value)
{
	OnMoveEvent.Broadcast(Value);
	UE_LOG(LogTemp, Warning, TEXT("Move"));
}

void AClownaggedonPlayerController::Look(const FInputActionValue& Value)
{
	OnLookEvent.Broadcast(Value);
}

void AClownaggedonPlayerController::Jump(const FInputActionValue& Value)
{
	OnJumpEvent.Broadcast(1);	
}

void AClownaggedonPlayerController::StopJumping(const FInputActionValue& Value)
{
	OnJumpEvent.Broadcast(0);
}
