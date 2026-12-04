#include "UeTdBridgeComponent.h"
#include "OSCManager.h"
#include "OSCClient.h"
#include "OSCMessage.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"

namespace
{
    int32 EventSequence = 0;

    FOSCMessage Make(const FString& Address)
    {
        FOSCMessage Msg;
        UOSCManager::SetOSCMessageAddress(Msg, UOSCManager::ConvertStringToOSCAddress(Address));
        return Msg;
    }

    void AddVector(FOSCMessage& Msg, const FVector& V)
    {
        UOSCManager::AddFloat(Msg, V.X);
        UOSCManager::AddFloat(Msg, V.Y);
        UOSCManager::AddFloat(Msg, V.Z);
    }

    FVector ToTdPosition(const FVector& P) { return FVector(P.Y, P.Z, -P.X) / 100.0; }

    // Cambia de base el quaternion y lo pasa a grados en orden Rx Ry Rz
    FVector ToTdRotation(const FQuat& Q)
    {
        const double x = -Q.Y, y = -Q.Z, z = Q.X, w = Q.W;
        const double Rx = FMath::Atan2(2 * (y * z + w * x), 1 - 2 * (x * x + y * y));
        const double Ry = FMath::Asin(FMath::Clamp(2 * (w * y - x * z), -1.0, 1.0));
        const double Rz = FMath::Atan2(2 * (x * y + w * z), 1 - 2 * (y * y + z * z));
        return FVector(Rx, Ry, Rz) * (180.0 / UE_DOUBLE_PI);
    }
}

UUeTdBridgeComponent::UUeTdBridgeComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UUeTdBridgeComponent::BeginPlay()
{
    Super::BeginPlay();
    Client = UOSCManager::CreateOSCClient(Ip, Port, TEXT("UeTdBridge"), this);
}

void UUeTdBridgeComponent::SendEvent(const FString& Name, float Value, const FString& Json)
{
    if (!Client) return;
    FOSCMessage Msg = Make(TEXT("/ue/event/") + Name);
    UOSCManager::AddInt32(Msg, ++EventSequence);
    UOSCManager::AddFloat(Msg, Value);
    UOSCManager::AddString(Msg, Json);
    Client->SendOSCMessage(Msg);
}

void UUeTdBridgeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* Fn)
{
    Super::TickComponent(DeltaTime, TickType, Fn);
    if (!Client || !GetOwner()) return;

    BeatTimer += DeltaTime;
    if (bSendHeartbeat && BeatTimer >= 1.f)
    {
        BeatTimer = 0.f;
        FOSCMessage Beat = Make(TEXT("/ue/health/heartbeat"));
        UOSCManager::AddFloat(Beat, GetWorld()->GetRealTimeSeconds());
        UOSCManager::AddFloat(Beat, DeltaTime > 0.f ? 1.f / DeltaTime : 0.f);
        UOSCManager::AddInt32(Beat, 1);
        Client->SendOSCMessage(Beat);
    }

    SendTimer += DeltaTime;
    if (SendTimer < 1.f / Rate) return;
    SendTimer = FMath::Fmod(SendTimer, 1.f / Rate);

    const FTransform T = GetOwner()->GetActorTransform();
    const FVector S = T.GetScale3D();
    FOSCMessage Msg = Make(FString::Printf(TEXT("/ue/actor/%s/transform"), *Id));
    AddVector(Msg, ToTdPosition(T.GetLocation()));
    AddVector(Msg, ToTdRotation(T.GetRotation()));
    AddVector(Msg, FVector(S.Y, S.Z, S.X));
    Client->SendOSCMessage(Msg);

    if (!bSendCamera) return;
    if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
    {
        FOSCMessage CamMsg = Make(TEXT("/ue/cam/main"));
        AddVector(CamMsg, ToTdPosition(Cam->GetCameraLocation()));
        AddVector(CamMsg, ToTdRotation(Cam->GetCameraRotation().Quaternion()));
        UOSCManager::AddFloat(CamMsg, Cam->GetFOVAngle());
        Client->SendOSCMessage(CamMsg);
    }
}
