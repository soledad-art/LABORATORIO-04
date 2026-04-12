// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroTrampa.h"

// Constructor
AMuroTrampa::AMuroTrampa()
{
    PrimaryActorTick.bCanEverTick = true; // se actualiza cada frame

    NombreMuro = "Muro Trampa";
    Resistencia = 50;

    VelocidadMovimiento = 40.0f;

    // Dirección inicial (ejemplo: eje Y)
    Direccion = FVector(0.0f, 1.0f, 0.0f);
}

void AMuroTrampa::BeginPlay()
{
    Super::BeginPlay();
}

void AMuroTrampa::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Movimiento lento
    FVector NuevaPosicion = GetActorLocation() + (Direccion * VelocidadMovimiento * DeltaTime);
    SetActorLocation(NuevaPosicion);
}

// Polimorfismo
void AMuroTrampa::Reaccionar()
{
    UE_LOG(LogTemp, Warning, TEXT("El muro trampa se está moviendo lentamente"));
}