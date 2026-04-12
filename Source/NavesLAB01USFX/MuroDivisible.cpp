// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroDivisible.h"
#include "NavesLAB01USFXGameMode.h"

AMuroDivisible::AMuroDivisible()
{
	NombreMuro = "Muro Divisible";
	Resistencia = 200;
	bSeHaDividido = false;
	DistanciaSeparacion = 320.0f; // Ajustado al tamaño de tu escala (3.0f)
}

void AMuroDivisible::Reaccionar()
{
    if (bSeHaDividido) return;

    UWorld* World = GetWorld();
    if (!World) return;

    AGameModeBase* GameModeBase = World->GetAuthGameMode();
    ANavesLAB01USFXGameMode* GM = Cast<ANavesLAB01USFXGameMode>(GameModeBase);

    if (GM)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        // Usamos el vector de la derecha del muro para el desplazamiento
        FVector Offset = GetActorRightVector() * DistanciaSeparacion;

        // SPAWN
        AMuro* HijoDer = World->SpawnActor<AMuro>(AMuro::StaticClass(), GetActorLocation() + Offset, GetActorRotation(), SpawnParams);
        AMuro* HijoIzq = World->SpawnActor<AMuro>(AMuro::StaticClass(), GetActorLocation() - Offset, GetActorRotation(), SpawnParams);

        if (HijoDer) GM->AMuros.Add(HijoDer);
        if (HijoIzq) GM->AMuros.Add(HijoIzq);

        bSeHaDividido = true;

        // DEBUG: Si ves esto, el código FUNCIONA
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Muro Divisible: ¡División Exitosa!"));
    }
}