// Fill out your copyright notice in the Description page of Project Settings.


#include "WarpPoint.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"

// Sets default values
AWarpPoint::AWarpPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

    // ワープ範囲を作成
    WarpRange = CreateDefaultSubobject<USphereComponent>(TEXT("WarpRange"));

    RootComponent = WarpRange;

    // ワープできる範囲
    WarpRange->SetSphereRadius(150.0f);

    // オーバーラップ判定を有効にする
    WarpRange->SetCollisionProfileName(TEXT("Trigger"));
    WarpRange->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
//ゲーム開始
void AWarpPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWarpPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// ワープ処理
void AWarpPoint::WarpPlayer(ACharacter* Player)
{
    if (Player == nullptr)
    {
        return;
    }

    // プレイヤーが範囲内にいるか確認
    if (WarpRange->IsOverlappingActor(Player))
    {
        // 指定した座標にワープ
        Player->TeleportTo(
            WarpLocation,
            Player->GetActorRotation()
        );
    }
}