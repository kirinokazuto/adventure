// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Animation/AnimMontage.h"
#include "alaterCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UTreasureManager;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);


UCLASS()
class ALTEREMOTIONS_API AalaterCharacter : public ACharacter
{
    GENERATED_BODY()

    /** Camera boom positioning the camera behind the character */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
    USpringArmComponent* CameraBoom;

    /** Follow camera */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
    UCameraComponent* FollowCamera;

    /** MappingContext */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputMappingContext* DefaultMappingContext;

    /** Jump Input Action */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* JumpAction;

    /** Move Input Action */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* MoveAction;

    /** Look Input Action */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* PowerJumpAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* AttackAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* SelectAttackAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* SpeedAction;

public:
    AalaterCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    UAnimMontage* AttackMontage;

    // ワープ入力
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* WarpAction;

    // お宝能力管理
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Treasure")
    UTreasureManager* TreasureManager;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
    bool bHasTakara = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
    bool bHasAttackTakara = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
    bool bAttackSelected = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
    bool bHasSpeedTakara = false;

    UFUNCTION()
    void PowerJump();

    UFUNCTION()
    void SelectAttack();

    UFUNCTION()
    void Attack();

    UFUNCTION()
    void SpeedUp();

    // Tキーでワープする関数
    UFUNCTION()
    void TryWarp();

protected:

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;


    //void MoveForward(float Value);
    //void MoveRight(float Value);

    //void Turn(float Value);
    //void LookUp(float Value);

    /** Called for movement input */
    void Move(const FInputActionValue& Value);

    /** Called for looking input */
    void Look(const FInputActionValue& Value);

protected:

    virtual void NotifyControllerChanged() override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
    /** Returns CameraBoom subobject **/
    FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
    /** Returns FollowCamera subobject **/
    FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};