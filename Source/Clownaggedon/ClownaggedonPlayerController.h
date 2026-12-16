// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ClownaggedonPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMove, const FInputActionValue&, Value);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLook, const FInputActionValue&, Value);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJump, const int8, Value);
UCLASS()
class CLOWNAGGEDON_API AClownaggedonPlayerController : public APlayerController
{
	AClownaggedonPlayerController();
	
	GENERATED_BODY()
	
public:
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;
	
	// General Input Actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* JumpAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;
	//
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void BeginPlay() override;
	
	// Input
	virtual void SetupInputComponent() override;
	
	// MOVEMENT
	UFUNCTION(BlueprintCallable)
	void Move(const FInputActionValue& Value);
	
	UPROPERTY(BlueprintAssignable)
	FOnMove OnMoveEvent;
	
	UFUNCTION(BlueprintCallable)
	void Look(const FInputActionValue& Value);
	
	UPROPERTY(BlueprintAssignable)
	FOnLook OnLookEvent;

	UFUNCTION(BlueprintCallable)
	void Jump(const FInputActionValue& Value);
	UFUNCTION(BlueprintCallable)
	void StopJumping(const FInputActionValue& Value);
	
	UPROPERTY(BlueprintAssignable)
	FOnJump OnJumpEvent;
	//
	
public:
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly)
	APawn* M_PossessedPawn;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool M_InputSet = false;

	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	// UUserWidget* M_CreatedWidget;
	
};
