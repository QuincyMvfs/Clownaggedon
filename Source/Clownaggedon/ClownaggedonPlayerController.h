// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ClownaggedonPlayerController.generated.h"

class UInputAction;
struct FInputActionValue;

UCLASS()
class CLOWNAGGEDON_API AClownaggedonPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
// 	// General Input Actions
// 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
// 	UInputAction* JumpAction;
// 	
// 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
// 	UInputAction* MoveAction;
// 	
// 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
// 	UInputAction* LookAction;
// 	//
// 	
// 	// MOVEMENT
// 	UFUNCTION(BlueprintCallable)
// 	void Move(const FInputActionValue& Value);
//
// 	UFUNCTION(BlueprintCallable)
// 	void Jump(const FInputActionValue& Value);
//
// 	UFUNCTION(BlueprintCallable)
// 	void Look(const FInputActionValue& Value);
// 	
// public:
// 	FVector2d M_MovementVector;
// 	
// 	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly)
// 	APawn* M_PossessedPawn;
//
// 	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
// 	bool M_InputSet = false;

	// UUserWidget* M_CreatedWidget;
	
};
