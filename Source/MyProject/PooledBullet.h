#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PooledBullet.generated.h"

UCLASS()
class MYPROJECT_API APooledBullet : public AActor
{
    GENERATED_BODY()

public:
    APooledBullet();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    void ActivateBullet(FVector Location, FRotator Rotation);
    void DeactivateBullet();

    bool bIsActive;

private:
    // 총알 이동 속도
    FVector MoveDirection;
    float MoveSpeed = 2000.f;

    // 3초 후 자동 반납용
    FTimerHandle ReturnTimerHandle;
};