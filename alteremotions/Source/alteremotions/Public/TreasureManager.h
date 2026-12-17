// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TreasureManager.generated.h"

class AalaterCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ALTEREMOTIONS_API UTreasureManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTreasureManager();

    // 現在使用している能力
    // 0 = なし
    // 1 = ジャンプ強化
    // 2 = 攻撃
    // 3 = スピードアップ
    // 4 = お宝4
    // 5 = お宝5
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Treasure")
    int32 CurrentPower = 0;

    // 通常のジャンプ力
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Treasure")
    float NormalJumpPower = 700.0f;

    // 強化後のジャンプ力
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Treasure")
    float PowerJumpValue = 1000.0f;

    // 通常の移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Treasure")
    float NormalSpeed = 500.0f;

    // 強化後の移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Treasure")
    float SpeedUpValue = 1200.0f;

    // 能力を切り替える
    UFUNCTION(BlueprintCallable, Category = "Treasure")
    void ChangePower(int32 PowerNumber);

    // 能力を解除する
    UFUNCTION(BlueprintCallable, Category = "Treasure")
    void ResetPower();

    // 現在の能力を取得
    UFUNCTION(BlueprintPure, Category = "Treasure")
    int32 GetCurrentPower() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	

    // プレイヤー
    UPROPERTY()
    AalaterCharacter* Player;
};
