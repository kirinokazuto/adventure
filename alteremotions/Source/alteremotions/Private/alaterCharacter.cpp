// Fill out your copyright notice in the Description page of Project Settings.

#include "alaterCharacter.h"

#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "WarpPoint.h"
#include "EngineUtils.h"
#include "Components/SphereComponent.h"
#include "TreasureManager.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

AalaterCharacter::AalaterCharacter()
{
    // お宝能力管理コンポーネントを作成
    TreasureManager = CreateDefaultSubobject<UTreasureManager>(TEXT("TreasureManager"));

    // Set size for collision capsule
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

    // Don't rotate when the controller rotates. Let that just affect the camera.
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Configure character movement
    GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

    // Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
    // instead of recompiling to adjust them
    GetCharacterMovement()->JumpZVelocity = 700.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 500.f;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
    GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

    // Create a camera boom (pulls in towards the player if there is a collision)
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
    CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

    // Create a follow camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
    FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm
}

void AalaterCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AalaterCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AalaterCharacter::NotifyControllerChanged()
{
    Super::NotifyControllerChanged();

    // Add Input Mapping Context
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

void AalaterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    // Set up action bindings
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

        // Jumping
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        EnhancedInputComponent->BindAction(PowerJumpAction,ETriggerEvent::Started,this,&AalaterCharacter::PowerJump);
        EnhancedInputComponent->BindAction(SelectAttackAction,ETriggerEvent::Started,this,&AalaterCharacter::SelectAttack);
        EnhancedInputComponent->BindAction(AttackAction,ETriggerEvent::Started,this,&AalaterCharacter::Attack);

        EnhancedInputComponent->BindAction(WarpAction,ETriggerEvent::Started,this,&AalaterCharacter::TryWarp);

        EnhancedInputComponent->BindAction(SpeedAction,ETriggerEvent::Started,this,&AalaterCharacter::SpeedUp);
        // Moving
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AalaterCharacter::Move);

        // Looking
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AalaterCharacter::Look);
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
    }
}

void AalaterCharacter::Look(const FInputActionValue& Value)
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

void AalaterCharacter::PowerJump()
{
    /*if (bHasTakara)
    {
        GetCharacterMovement()->JumpZVelocity = 1000.0f;
    }*/

    // お宝1の能力を選択
    if (TreasureManager)
    {
        TreasureManager->ChangePower(1);
    }
}

void AalaterCharacter::SelectAttack()
{
    /*if (bHasAttackTakara)
    {
        bAttackSelected = true;

        GEngine->AddOnScreenDebugMessage(
            -1,
            2.f,
            FColor::Red,
            TEXT("Attack Selected!")
        );
    }*/

    // お宝2の能力を選択
    if (TreasureManager)
    {
        TreasureManager->ChangePower(2);
    }
}

void AalaterCharacter::Attack()
{
    if (bHasAttackTakara && bAttackSelected && TreasureManager && TreasureManager->GetCurrentPower() == 2)
    {
        if (AttackMontage)
        {
            float Result = PlayAnimMontage(AttackMontage);

            if (Result > 0.f)
            {
                GEngine->AddOnScreenDebugMessage(
                    -1,
                    2.f,
                    FColor::Green,
                    TEXT("Montage Success!")
                );
            }
            else
            {
                GEngine->AddOnScreenDebugMessage(
                    -1,
                    2.f,
                    FColor::Yellow,
                    TEXT("Montage Failed!")
                );
            }
        }
    }
}

void AalaterCharacter::SpeedUp()
{
    /*if (bHasSpeedTakara)
    {
        GetCharacterMovement()->MaxWalkSpeed = 1200.f;

        GEngine->AddOnScreenDebugMessage(
            -1,
            3.f,
            FColor::Blue,
            TEXT("Speed Up!")
        );
    }*/

    // お宝3の能力を選択
    if (TreasureManager)
    {
        TreasureManager->ChangePower(3);
    }
}

void AalaterCharacter::Move(const FInputActionValue& Value)
{
    // input is a Vector2D
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // find out which way is forward
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        // get forward vector
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

        // get right vector 
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // add movement 
        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AalaterCharacter::TryWarp()
{
    // マップ内のワープ地点を探す
    for (TActorIterator<AWarpPoint> It(GetWorld()); It; ++It)
    {
        AWarpPoint* Warp = *It;

        // プレイヤーが範囲内にいる場合
        if (Warp->WarpRange->IsOverlappingActor(this))
        {
            Warp->WarpPlayer(this);
            break;
        }
    }
}