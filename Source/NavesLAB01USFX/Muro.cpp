// Fill out your copyright notice in the Description page of Project Settings.


#include "Muro.h"
#include "UObject/ConstructorHelpers.h"

AMuro::AMuro()//constructor
{
    PrimaryActorTick.bCanEverTick = false;

    // Crear malla
    MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));
    RootComponent = MallaMuro;

    // Buscar el mesh de cubo
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshCubo(TEXT("/Engine/BasicShapes/Cube"));

    if (MeshCubo.Succeeded())
    {
        MallaMuro->SetStaticMesh(MeshCubo.Object);
    }

    MallaMuro->SetCollisionProfileName(TEXT("BlockAll"));

    // Escalar para que parezca muro (rectangular)
    MallaMuro->SetWorldScale3D(FVector(3.0f, 0.5f, 2.0f));
    // X = largo
    // Y = grosor
    // Z = altura

    // Valores iniciales
    NombreMuro = "Muro Base";
    Resistencia = 100;
}

void AMuro::BeginPlay()
{
    Super::BeginPlay();
}

// Método virtual base
void AMuro::Reaccionar()
{
    UE_LOG(LogTemp, Warning, TEXT("El muro base no hace nada especial"));
}