// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"

#include "EnemigoMerodeador.h" 
#include "EnemigoEscudo.h"

#include "Pippo.h"
#include "Pip1.h" // Incluimos al perseguidor
#include "Pip2.h"

#include "Muro.h"
#include "MuroBloque.h"
#include "MuroTrampa.h"

#include "MuroFasma.h"
#include "MuroDivisible.h"

#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"


ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
	// set default pawn class to our character class
    PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
	Super::BeginPlay();
  
    UWorld* World = GetWorld();
    if (!World) return;

    // Spawn 20 naves y agregar a array
    for (int32 i = 0; i < 20; i++)
    {
        FVector UbicacionSpawn(FMath::RandRange(-800, 800), FMath::RandRange(-800, 800), 150);
        AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

        if (NuevaNave)
        {
            NuevaNave->bMovimientoAutonomo = true;
            AEnemigos.Add(NuevaNave);
        }
    }

    //  Spawn del Merodeador (Acechador)
    FVector PosMerodeador(800.0f, 400.0f, 150.0f);
    AEnemigoMerodeador* Merodeador = World->SpawnActor<AEnemigoMerodeador>(
        AEnemigoMerodeador::StaticClass(),
        PosMerodeador,
        FRotator::ZeroRotator
    );

    if (Merodeador)
    {
        Merodeador->bMovimientoAutonomo = true;
        AEnemigos.Add(Merodeador); // Se agrega al contenedor general de enemigos
        UE_LOG(LogTemp, Log, TEXT("Merodeador spawnado y registrado"));
    }
    // escudo 
    FVector PosEscudo(800.0f, -400.0f, 150.0f);
    AEnemigoEscudo* Escudo = World->SpawnActor<AEnemigoEscudo>(
        AEnemigoEscudo::StaticClass(),
        PosEscudo,
        FRotator::ZeroRotator
    );

    if (Escudo)
    {
        Escudo->bMovimientoAutonomo = true;
        AEnemigos.Add(Escudo); // También al array de enemigos
        UE_LOG(LogTemp, Log, TEXT("Enemigo Escudo spawnado y registrado"));
    }
    
    //Spawn muros
    for (int32 i = 0; i < 15; i++)
    {
        FVector Posicion(-600 + (i * 350), 400.0f, 100.0f);

        AMuro* Muro = nullptr;

        if (i % 4 == 0)
        {
            Muro = World->SpawnActor<AMuroBloque>(
                AMuroBloque::StaticClass(),
                Posicion,
                FRotator::ZeroRotator
            );
        }
        else if (i % 4 == 1)
        {
            Muro = World->SpawnActor<AMuroTrampa>(AMuroTrampa::StaticClass(), Posicion, FRotator::ZeroRotator);
        }
        else if (i % 4 == 2)
        {
            Muro = World->SpawnActor<AMuroFasma>(AMuroFasma::StaticClass(), Posicion, FRotator::ZeroRotator);
        }
        else if (i % 4 == 3) {
            Muro = World->SpawnActor<AMuroDivisible>(AMuroDivisible::StaticClass(), Posicion, FRotator::ZeroRotator);
        }
        else
        {
            Muro = World->SpawnActor<AMuroTrampa>(
                AMuroTrampa::StaticClass(),
                Posicion,
                FRotator::ZeroRotator
            );
        }

        if (Muro)
        {
            AMuros.Add(Muro);
        }
    }

    /** 3. SPAWN DE JERARQUÍA PIPPO (POLIMORFISMO) */
      // Spawneamos uno de cada uno para demostrar el comportamiento diferenciado
    FVector BasePos(0, 800, 150);

    // Objeto Padre (Pippo)
    APippo* P0 = World->SpawnActor<APippo>(APippo::StaticClass(), BasePos, FRotator::ZeroRotator);
    if (P0) MisEntidadesPippo.Add(P0);

    // Objeto Hijo 1 (Pip1 - Perseguidor)
    APip1* P1 = World->SpawnActor<APip1>(APip1::StaticClass(), BasePos + FVector(200, 0, 0), FRotator::ZeroRotator);
    if (P1) MisEntidadesPippo.Add(P1);

    // Objeto Hijo 2 (Pip2 - Espejo)
    APip2* P2 = World->SpawnActor<APip2>(APip2::StaticClass(), BasePos + FVector(400, 0, 0), FRotator::ZeroRotator);
    if (P2) MisEntidadesPippo.Add(P2);

    // Referencia al jugador y Timer
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    World->GetTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::FormarNavesFrentePawn, IntervaloFormacion, true);

    // Obtener Pawn jugador
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    
    // Iniciar timer cada 5 seg
    GetWorldTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::FormarNavesFrentePawn, IntervaloFormacion, true);
    
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 1. LÓGICA DE TIEMPO (CONSIGNA: 5 segundos alternados)
    static float Cronometro = 0.0f;
    static bool bEstadoFormacion = false; // Controla si deben estar formadas o libres

    Cronometro += DeltaTime;

    if (Cronometro >= 5.0f)
    {
        Cronometro = 0.0f; // Reiniciamos el reloj cada 5s
        bEstadoFormacion = !bEstadoFormacion; // Cambiamos el modo

        // Actualizamos el estado de todas las naves
        for (AEnemigo* Nave : AEnemigos)
        {
            if (Nave)
            {
                // Si bEstadoFormacion es true, autonomía es false (van a formación)
                Nave->bMovimientoAutonomo = !bEstadoFormacion;
            }
        }
    }

    // 2. EJECUCIÓN DE FORMACIÓN (Solo si el estado es positivo)
    if (bEstadoFormacion)
    {
        FormarNavesFrentePawn();
    }

    // 3. EVITAR QUE LOS MUROS SE CRUCEN (Tu código original)
    for (int32 i = 0; i < AMuros.Num(); i++)
    {
        for (int32 j = i + 1; j < AMuros.Num(); j++)
        {
            if (AMuros[i] && AMuros[j])
            {
                float Dist = FVector::Dist(AMuros[i]->GetActorLocation(), AMuros[j]->GetActorLocation());
                if (Dist < 150.f)
                {
                    FVector Dir = AMuros[i]->GetActorLocation() - AMuros[j]->GetActorLocation();
                    Dir.Normalize();
                    AMuros[i]->AddActorWorldOffset(Dir * 10);
                    AMuros[j]->AddActorWorldOffset(-Dir * 10);
                }
            }
        }
    }

    // 4. REACCIÓN POLIMÓRFICA DE MUROS
    for (AMuro* Muro : AMuros)
    {
        if (Muro) Muro->Reaccionar();
    }

    /** LÓGICA POLIMÓRFICA DE PIPPOS */
    // Aquí se cumple el requerimiento: tratamos a todos como APippo
    for (APippo* Entidad : MisEntidadesPippo)
    {
        if (Entidad)
        {
            // Se ejecuta la versión específica de cada clase hija
            Entidad->AccionPrincipal(DeltaTime);
        }
    }
}


void ANavesLAB01USFXGameMode::FormarNavesFrentePawn()
{
    if (!PlayerPawn || AEnemigos.Num() == 0) 
        return;

    FVector UbicacionPawn = PlayerPawn->GetActorLocation();
    FRotator RotacionPawn = PlayerPawn->GetActorRotation();

    // Posición delante del Pawn (offset frontal)
    FVector DireccionFrente = RotacionPawn.Vector();
    FVector PosicionBase = UbicacionPawn + (DireccionFrente * -500);  // 500uu delante

    // Formar verticalmente
    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        if (AEnemigo* Nave = AEnemigos[i])
        {
            // Interpolar suavemente a posición de formación
            FVector PosicionFormacion(PosicionBase.X, PosicionBase.Y + (i * EspaciadoVertical), PosicionBase.Z);
			Nave->PosicionDestinoGameMode = PosicionFormacion;
            //Nave->SetActorLocation(FMath::VInterpTo(Nave->GetActorLocation(), PosicionFormacion, GetWorld()->GetDeltaSeconds(), 2.0f));
            Nave->SetActorRotation(FRotator(0, 0, RotacionPawn.Pitch));  // Miran igual que Pawn
			Nave->bMovimientoAutonomo = false;  // Pausar movimiento autónomo
        }
    }

        UE_LOG(LogTemp, Warning, TEXT("¡Naves formadas frente al jugador!"));

    /*if (!PlayerPawn) return;
    FVector UbicacionJugador = PlayerPawn->GetActorLocation();
    FRotator RotacionJugador = PlayerPawn->GetActorRotation();
    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        if (AEnemigos[i])
        {
            float DesplazamientoY = (i - AEnemigos.Num() / 2) * EspaciadoVertical;
            FVector NuevaUbicacion = UbicacionJugador + RotacionJugador.RotateVector(FVector(200, DesplazamientoY, 0));
            AEnemigos[i]->SetActorLocation(NuevaUbicacion);
        }
	}*/
}

/*
           // En lugar de la línea recta:
for (int32 i = 0; i < 8; i++)
{
    float Radio = 500.0f;
    float Angulo = i * (360.0f / 8.0f); // Distribución en 360 grados
    float Radianes = FMath::DegreesToRadians(Angulo);

    FVector PosicionCirculo(
        FMath::Cos(Radianes) * Radio, 
        FMath::Sin(Radianes) * Radio, 
        100.0f
    );

    // ... el resto del Spawn igual ...
}




for (AMuro* Muro : AMuros)
{
    if (Muro)
    {
        FVector AlCentro = FVector::ZeroVector - Muro->GetActorLocation();
        AlCentro.Normalize();

        // Se mueven suavemente hacia el centro del mapa
        Muro->AddActorWorldOffset(AlCentro * 1.5f);

        Muro->Reaccionar();
    }
}


  v en lugar de recto

for (int32 i = 0; i < AEnemigos.Num(); i++)
{
    if (AEnemigo* Nave = AEnemigos[i])
    {
        // El offset en X depende de 'i' para crear la punta de la flecha
        float OffsetV = FMath::Abs(i - (AEnemigos.Num() / 2)) * 100.0f;

        FVector PosicionFormacion(
            PosicionBase.X - OffsetV, // Empuja hacia atrás los extremos
            PosicionBase.Y + (i * EspaciadoVertical),
            PosicionBase.Z
        );

        Nave->PosicionDestinoGameMode = PosicionFormacion;
        Nave->bMovimientoAutonomo = false;
    }
}
*/
