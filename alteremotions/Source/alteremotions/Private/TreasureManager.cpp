// Fill out your copyright notice in the Description page of Project Settings.


#include "TreasureManager.h"
#include "alaterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values for this component's properties
UTreasureManager::UTreasureManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	Player = nullptr;
}


// Called when the game starts
void UTreasureManager::BeginPlay()
{
	Super::BeginPlay();

	// このコンポーネントを持っているプレイヤーを取得
	Player = Cast<AalaterCharacter>(GetOwner());

	if (Player)
	{
		// 現在の通常速度を保存
		NormalJumpPower =
			Player->GetCharacterMovement()->JumpZVelocity;

		NormalSpeed =
			Player->GetCharacterMovement()->MaxWalkSpeed;
	}
	
}

// 現在の能力を解除
void UTreasureManager::ResetPower()
{
    if (!Player)
    {
        return;
    }

    // ジャンプ力を通常に戻す
    Player->GetCharacterMovement()->JumpZVelocity =
        NormalJumpPower;

    // 移動速度を通常に戻す
    Player->GetCharacterMovement()->MaxWalkSpeed =
        NormalSpeed;

    // 攻撃選択を解除
    Player->bAttackSelected = false;

    // 能力なし
    CurrentPower = 0;
}

// 能力切り替え
void UTreasureManager::ChangePower(int32 PowerNumber)
{
    if (!Player)
    {
        return;
    }

    // お宝を取得しているか確認
    switch (PowerNumber)
    {
    case 1:

        if (!Player->bHasTakara)
        {
            return;
        }

        break;

    case 2:

        if (!Player->bHasAttackTakara)
        {
            return;
        }

        break;

    case 3:

        if (!Player->bHasSpeedTakara)
        {
            return;
        }

        break;

    case 4:
        // お宝4は後で追加
        return;

    case 5:
        // お宝5は後で追加
        return;

    default:
        return;
    }

    // 同じ能力を選択した場合は何もしない
    if (CurrentPower == PowerNumber)
    {
        return;
    }

    // 現在の能力を解除
    ResetPower();

    // 新しい能力を選択
    CurrentPower = PowerNumber;

    // 能力を発動
    switch (CurrentPower)
    {
    case 1:

        // ジャンプ力上昇
        Player->GetCharacterMovement()->JumpZVelocity =
            PowerJumpValue;

        break;

    case 2:

        // 攻撃能力
        Player->bAttackSelected = true;

        break;

    case 3:

        // スピードアップ
        Player->GetCharacterMovement()->MaxWalkSpeed =
            SpeedUpValue;

        break;
    }

    // 能力切り替えメッセージ
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            2.f,
            FColor::Yellow,
            FString::Printf(
                TEXT("Power Change : %d"),
                CurrentPower
            )
        );
    }
}

// 現在の能力を取得
int32 UTreasureManager::GetCurrentPower() const
{
    return CurrentPower;
}