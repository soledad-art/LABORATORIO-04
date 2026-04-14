// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneradorCamino.h"
#include "Engine/World.h"
#include "MuroBloque.h"

AGeneradorCamino::AGeneradorCamino()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AGeneradorCamino::BeginPlay()
{
    Super::BeginPlay();

    CrearCaminoNivel();
}

void AGeneradorCamino::CrearCaminoNivel()
{
    UWorld* World = GetWorld();
    if (!World) return;

    FVector PuntoGeneracion(-2000.0f, 0.0f, 100.0f);

    for (int32 i = 0; i < 15; i++)
    {
        // Avanza en X y genera variación en Y
        PuntoGeneracion += FVector(
            400.0f,
            FMath::RandRange(-200.0f, 200.0f),
            0.0f
        );

        // Crear bloque del camino
        AMuro* BloqueCamino = World->SpawnActor<AMuroBloque>(
            AMuroBloque::StaticClass(),
            PuntoGeneracion,
            FRotator::ZeroRotator
        );

        if (BloqueCamino)
        {
            // Guardar en tu lista template
            ListaCamino.InsertarAlFinal(BloqueCamino);
        }
    }
}

