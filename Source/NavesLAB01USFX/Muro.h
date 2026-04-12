// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Muro.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuro : public AActor
{
	GENERATED_BODY()
public:
    AMuro();

    // POLIMORFISMO
    virtual void Reaccionar();

    // ENCAPSULACIÓN (Getters)
    FString GetNombreMuro() const { return NombreMuro; }
    int32 GetResistencia() const { return Resistencia; }

    // ENCAPSULACIÓN (Setter opcional)
    void SetResistencia(int32 NuevaResistencia) { Resistencia = NuevaResistencia; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MallaMuro;

    // Datos encapsulados
    UPROPERTY(EditAnywhere)
    FString NombreMuro;

    UPROPERTY(EditAnywhere)
    int32 Resistencia;
};



/*
1. Clase Padre Base (APippo)
Cumples con la creación de una entidad general derivada de AActor.

Encapsulamiento: Aunque en el código del GameMode accedes a los objetos, en la definición de Pippo.h sus atributos (como velocidad o posición) deben estar bajo protected o private para cumplir con la consigna de "atributos encapsulados".

Método Virtual: Tienes el método virtual void AccionPrincipal(float DeltaTime), que define el comportamiento base (normalmente estar estático o un movimiento simple).

2. Dos Clases Hijas con Comportamientos Diferenciados
Has creado dos derivaciones que sobrescriben (override) el método virtual, dándoles una identidad única:

APip1 (Perseguidor): Su comportamiento polimórfico consiste en calcular la dirección hacia el jugador y moverse hacia él. Sobrescribe AccionPrincipal para incluir lógica de rastreo.

APip2 (Espejo): Su comportamiento es distinto; en lugar de perseguir, copia o invierte los movimientos del jugador (comportamiento tipo "espejo").

3. Evidencia de Polimorfismo en C++
Este es el punto más fuerte de tu código. En tu Tick del GameMode tienes esto:

*/

/*
// Spawn muros en forma de ola
for (int32 i = 0; i < 8; i++)
{
    // 1. Definimos la base de la X (separación horizontal)
    float EspaciadoX = 300.0f;
    float PosX = -1000.0f + (i * EspaciadoX);

    // 2. Aplicamos la función SENO para la coordenada Y
    // Amplitud: Qué tan alta es la ola (ej. 400 unidades)
    // Frecuencia: Qué tan juntas están las crestas (ej. 0.005)
    float Amplitud = 400.0f;
    float Frecuencia = 0.01f;
    float PosY = FMath::Sin(PosX * Frecuencia) * Amplitud;

    FVector Posicion(PosX, PosY, 150.0f);

    AMuro* Muro = nullptr;

    // Tu lógica de tipos (Módulo 4)
    if (i % 4 == 0) Muro = World->SpawnActor<AMuroBloque>(AMuroBloque::StaticClass(), Posicion, FRotator::ZeroRotator);
    else if (i % 4 == 1) Muro = World->SpawnActor<AMuroTrampa>(AMuroTrampa::StaticClass(), Posicion, FRotator::ZeroRotator);
    else if (i % 4 == 2) Muro = World->SpawnActor<AMuroFasma>(AMuroFasma::StaticClass(), Posicion, FRotator::ZeroRotator);
    else if (i % 4 == 3) Muro = World->SpawnActor<AMuroDivisible>(AMuroDivisible::StaticClass(), Posicion, FRotator::ZeroRotator);

    if (Muro)
    {
        AMuros.Add(Muro);
    }
}




void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    float Tiempo = GetWorld()->GetTimeSeconds();

    for (AMuro* Muro : AMuros)
    {
        if (Muro)
        {
            FVector Loc = Muro->GetActorLocation();

            // Modificamos la Y dinámicamente basándonos en su X y el Tiempo
            // Esto crea el efecto de que la onda "viaja" por los muros
            float NuevaY = FMath::Sin((Loc.X * 0.01f) + (Tiempo * 2.0f)) * 300.0f;

            Muro->SetActorLocation(FVector(Loc.X, NuevaY, Loc.Z));

            // Llamada polimórfica obligatoria
            Muro->Reaccionar();
        }
    }
    // ... resto de tu lógica de Pippos ...
}
*/