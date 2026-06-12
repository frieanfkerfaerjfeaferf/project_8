#include "MyProjectGameMode.h"

void AMyProjectGameMode::BeginPlay()
{
    Super::BeginPlay();

    // 서브시스템 가져오기
    UGameInstance* GI = GetGameInstance();
    if (GI)
    {
        UMyPoolSubsystem* PoolSub = GI->GetSubsystem<UMyPoolSubsystem>();
        if (PoolSub && BulletClassToPool)
        {
            // 총알 10개 미리 만들기
            PoolSub->InitPool(BulletClassToPool, 10);
        }
    }
}