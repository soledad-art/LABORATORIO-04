// Fill out your copyright notice in the Description page of Project Settings.

#include "MuroBloque.h"

// Constructor
AMuroBloque::AMuroBloque()
{
    // Este muro es más fuerte
    NombreMuro = "Muro Bloque";
    Resistencia = 200;

    // No necesita Tick (no se mueve)
    PrimaryActorTick.bCanEverTick = false;
}

// Comportamiento distinto
void AMuroBloque::Reaccionar()
{
    UE_LOG(LogTemp, Warning, TEXT("El muro bloque permanece firme y detiene todo"));
}