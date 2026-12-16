// Copyright Epic Games, Inc. All Rights Reserved.

#include "ClownaggedonCharacter.h"

#include "ClownaggedonPlayerController.h"
#include "ClownaggedonProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AClownaggedonCharacter

void AClownaggedonCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (NewController != nullptr)
	{
		if (Cast<AClownaggedonPlayerController>(NewController))
		{
			ClownaggedonPlayerController = Cast<AClownaggedonPlayerController>(NewController);
			UE_LOG(LogTemp, Warning, TEXT("Possessed, %s"), *NewController->GetName());
			
			ClownaggedonPlayerController->OnLookEvent.AddUniqueDynamic(this, &AClownaggedonCharacter::Look);
			ClownaggedonPlayerController->OnMoveEvent.AddUniqueDynamic(this, &AClownaggedonCharacter::Move);
			ClownaggedonPlayerController->OnJumpEvent.AddUniqueDynamic(this, &AClownaggedonCharacter::ToggleJump);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Not Possessed By NewController, %s"), *NewController->GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("NULL, %s"), *NewController->GetName());
	}
	
}

AClownaggedonCharacter::AClownaggedonCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
		
	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	Mesh1P->SetRelativeLocation(FVector(-30.f, 0.f, -150.f));

}

void AClownaggedonCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add movement 
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void AClownaggedonCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AClownaggedonCharacter::ToggleJump(int8 Value)
{
	if (Value == 0)
	{
		ACharacter::StopJumping();
	}
	else if (Value == 1)
	{
		ACharacter::Jump();
	}
}
