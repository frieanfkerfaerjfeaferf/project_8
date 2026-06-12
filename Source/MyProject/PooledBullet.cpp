#include "PooledBullet.h"
#include "MyPoolSubsystem.h"

APooledBullet::APooledBullet()
{
    PrimaryActorTick.bCanEverTick = true;
    bIsActive = false;
}

void APooledBullet::BeginPlay()
{
    Super::BeginPlay();
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    SetActorTickEnabled(false);
}

void APooledBullet::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 활성화 상태일 때만 앞으로 이동
    if (bIsActive)
    {
        FVector NewLocation = GetActorLocation() + MoveDirection * MoveSpeed * DeltaTime;
        SetActorLocation(NewLocation);
    }
}

void APooledBullet::ActivateBullet(FVector Location, FRotator Rotation)
{
    bIsActive = true;
    SetActorLocation(Location);
    SetActorRotation(Rotation);
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    SetActorTickEnabled(true);

    // 바라보는 방향으로 날아가게
    MoveDirection = Rotation.Vector();

    
    GetWorldTimerManager().SetTimer(
        ReturnTimerHandle,
        this,
        &APooledBullet::DeactivateBullet,
        3.0f,   // 3초 후
        false   // 한 번만 실행
    );
}

void APooledBullet::DeactivateBullet()
{
    bIsActive = false;
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    SetActorTickEnabled(false);
    SetActorLocation(FVector(0.f, 0.f, -10000.f));

    // 시간 남아있으면 취소
    GetWorldTimerManager().ClearTimer(ReturnTimerHandle);

    //반납
    UGameInstance* GI = GetGameInstance();
    if (GI)
    {
        UMyPoolSubsystem* PoolSub = GI->GetSubsystem<UMyPoolSubsystem>();
        if (PoolSub)
        {
            PoolSub->ReturnBulletToPool(this);
        }
    }
}