# Feedback Subsystem Plugin

> [🇬🇧 English Version](#english-version) | [🇫🇷 Version Française](#version-française)

---

<a name="english-version"></a>
## 🇬🇧 English Version

**FeedbackSubsystemPlugin** is a lightweight, data-driven Unreal Engine plugin designed to centralize and manage "Juice" (Audio, VFX, and Camera Shakes). It helps developers add polish to their games quickly while automatically handling performance and audio clutter issues (spamming sounds or particles).

## Key Features

*   **Data-Driven Workflow**: Define your effects (Sound + Niagara + Camera Shake) in a single `FeedbackDataAsset`.
*   **Automatic Throttling**: Prevents audio clipping and performance drops by limiting how many instances of the same feedback can play per frame.
*   **Cooldown Management**: Prevents spamming (e.g., machine gun impact sounds) with a configurable cooldown per feedback type.
*   **Variations**: Built-in support for random Pitch, Volume, and Scale variations to make repetitive actions sound and look organic.
*   **Easy to Use**: callable from Blueprints and C++ via a World Subsystem.

---

## Classes Overview

### 1. UFeedbackDataAsset
This is the heart of the system. It replaces the need to manually spawn an Emitter, then a Sound, then a Camera Shake in your logic.

**Properties:**
*   **Audio**:
    *   `Sound`: The `USoundBase` (Wave or Cue) to play.
    *   `VolumeRange`: Random volume multiplier [Min, Max].
    *   `PitchRange`: Random pitch multiplier [Min, Max].
*   **VFX**:
    *   `NiagaraSystem`: The `UNiagaraSystem` to spawn.
    *   `VFXScaleRange`: Random scale multiplier [Min, Max].
*   **Camera**:
    *   `CameraShake`: The `UCameraShakeBase` class to play.
*   **Limits**:
    *   `Cooldown`: Time in seconds before this specific feedback can trigger again.
    *   `MaxInstancesPerFrame`: Hard limit on how many times this feedback can spawn in a single frame.

### 2. UFeedbackSubsystem (World Subsystem)
The manager that handles the playback logic. Being a `WorldSubsystem`, it's automatically available in any level.

**Functions:**
*   `PlayFeedbackAtLocation(Data, Location, Rotation)`: Spawns the effect at a static position.
*   `PlayFeedbackAttached(Data, Parent, Socket, Offset)`: Spawns the effect attached to a component (useful for moving projectiles or characters).
*   `PlayCameraShake(ShakeClass, Location, Radius...)`: A helper wrapper around `UGameplayStatics::PlayWorldCameraShake`.

---

## How To Use

### Step 1: Create a Feedback Asset
1.  Right-click in the Content Browser.
2.  Go to **Miscellaneous -> Data Asset**.
3.  Search for **FeedbackDataAsset** and select it.
4.  Name it (e.g., `DA_Feedback_Explosion`).
5.  Open it and assign your Sound, Niagara System, and Camera Shake.
6.  *Optional*: Tweak `Cooldown` (e.g., 0.1s) and `PitchRange` (e.g., 0.9 - 1.1) for variety.

### Step 2: Play Feedback in Blueprint
1.  Open any Blueprint (e.g., your Character or a Projectile).
2.  Right-click the graph and type **"Get Feedback Subsystem"** (or look under `World Subsystems`).
3.  Drag off the Subsystem node and search for **"Play Feedback at Location"**.
4.  Select your `DA_Feedback_Explosion` asset in the **Data** pin.
5.  Connect the Location (e.g., `GetActorLocation` or `Hit.Location`).

### Step 3: Play Attached Feedback
If you have a looping effect or a sound that needs to travel with a missile:
1.  Get the **Feedback Subsystem**.
2.  Call **"Play Feedback Attached"**.
3.  Pass the primitive component you want to attach to (e.g., the Mesh of the projectile).

---

## C++ Usage Example

You can easily access the subsystem from any Actor:

```cpp
#include "FeedbackSubsystem.h"
#include "FeedbackDataAsset.h"

void AMyCharacter::FireWeapon()
{
    // ... weapon logic ...

    if (FireFeedbackAsset)
    {
        if (UFeedbackSubsystem* FeedbackSys = GetWorld()->GetSubsystem<UFeedbackSubsystem>())
        {
            FeedbackSys->PlayFeedbackAttached(FireFeedbackAsset, GetMesh(), FName("MuzzleSocket"));
        }
    }
}
```

## Installation

1.  Copy the `FeedbackSubsystemPlugin` folder into your project's `Plugins` directory.
2.  Regenerate project files.
3.  Enable the plugin in **Edit -> Plugins**.
4.  Restart the editor.

## Requirements
*   Unreal Engine 5.x
*   Niagara Plugin (Enabled by default)

---

<a name="version-française"></a>
## 🇫🇷 Version Française

**FeedbackSubsystemPlugin** est un plugin Unreal Engine léger et piloté par les données (Data-Driven), conçu pour centraliser et gérer le "Juice" (Audio, VFX et Camera Shakes). Il aide les développeurs à ajouter du polish à leurs jeux rapidement tout en gérant automatiquement les problèmes de performance et de saturation sonore (spam de sons ou de particules).

### Fonctionnalités Clés

*   **Workflow Data-Driven** : Définissez vos effets (Son + Niagara + Camera Shake) dans un seul asset : `FeedbackDataAsset`.
*   **Throttling Automatique** : Empêche la saturation audio et les chutes de FPS en limitant combien d'instances du même feedback peuvent être jouées par frame.
*   **Gestion du Cooldown** : Évite le spam (ex: le bruit d'impact d'une mitraillette) grâce à un temps de recharge configurable par type de feedback.
*   **Variations** : Support natif des variations aléatoires de Pitch, Volume et Échelle (Scale) pour rendre les actions répétitives plus organiques.
*   **Facile à utiliser** : Appelable depuis les Blueprints et le C++ via un World Subsystem.

---

### Aperçu des Classes

#### 1. UFeedbackDataAsset
C'est le cœur du système. Il remplace le besoin de spawner manuellement un Emitter, puis un Son, puis un Camera Shake dans votre logique de jeu.

**Propriétés :**
*   **Audio** :
    *   `Sound` : Le `USoundBase` (Wave ou Cue) à jouer.
    *   `VolumeRange` : Multiplicateur de volume aléatoire [Min, Max].
    *   `PitchRange` : Multiplicateur de pitch aléatoire [Min, Max].
*   **VFX** :
    *   `NiagaraSystem` : Le système particulaire `UNiagaraSystem` à faire apparaître.
    *   `VFXScaleRange` : Multiplicateur d'échelle aléatoire [Min, Max].
*   **Camera** :
    *   `CameraShake` : La classe de `UCameraShakeBase` à jouer.
*   **Limites** :
    *   `Cooldown` : Temps en secondes avant que ce feedback spécifique puisse être déclenché à nouveau.
    *   `MaxInstancesPerFrame` : Limite stricte du nombre de fois que ce feedback peut apparaître dans une seule frame.

#### 2. UFeedbackSubsystem (World Subsystem)
Le gestionnaire qui s'occupe de la logique de lecture. En tant que `WorldSubsystem`, il est automatiquement disponible dans n'importe quel niveau.

**Fonctions :**
*   `PlayFeedbackAtLocation(Data, Location, Rotation)` : Fait apparaître l'effet à une position statique.
*   `PlayFeedbackAttached(Data, Parent, Socket, Offset)` : Fait apparaître l'effet attaché à un composant (utile pour les projectiles en mouvement ou les personnages).
*   `PlayCameraShake(ShakeClass, Location, Radius...)` : Une fonction utilitaire encapsulant `UGameplayStatics::PlayWorldCameraShake`.

---

### Mode d'Emploi

#### Étape 1 : Créer un Asset de Feedback
1.  Faites un clic droit dans le Content Browser.
2.  Allez dans **Miscellaneous -> Data Asset**.
3.  Cherchez **FeedbackDataAsset** et sélectionnez-le.
4.  Nommez-le (ex: `DA_Feedback_Explosion`).
5.  Ouvrez-le et assignez votre Son, Système Niagara et Camera Shake.
6.  *Optionnel* : Ajustez le `Cooldown` (ex: 0.1s) et le `PitchRange` (ex: 0.9 - 1.1) pour ajouter de la variété.

#### Étape 2 : Jouer le Feedback en Blueprint
1.  Ouvrez n'importe quel Blueprint (ex: votre Character ou un Projectile).
2.  Faites un clic droit dans le graph et tapez **"Get Feedback Subsystem"** (ou cherchez sous `World Subsystems`).
3.  Tirez un fil depuis le nœud Subsystem et cherchez **"Play Feedback at Location"**.
4.  Sélectionnez votre asset `DA_Feedback_Explosion` dans la pin **Data**.
5.  Connectez la Location (ex: `GetActorLocation` ou `Hit.Location`).

#### Étape 3 : Jouer un Feedback Attaché
Si vous avez un effet en boucle ou un son qui doit voyager avec un missile :
1.  Récupérez le **Feedback Subsystem**.
2.  Appelez **"Play Feedback Attached"**.
3.  Passez le composant primitif auquel vous voulez attacher l'effet (ex: le Mesh du projectile).

---

### Exemple d'Utilisation C++

Vous pouvez facilement accéder au subsystem depuis n'importe quel Actor :

```cpp
#include "FeedbackSubsystem.h"
#include "FeedbackDataAsset.h"

void AMyCharacter::FireWeapon()
{
    // ... logique de l'arme ...

    if (FireFeedbackAsset)
    {
        if (UFeedbackSubsystem* FeedbackSys = GetWorld()->GetSubsystem<UFeedbackSubsystem>())
        {
            FeedbackSys->PlayFeedbackAttached(FireFeedbackAsset, GetMesh(), FName("MuzzleSocket"));
        }
    }
}
```

### Installation

1.  Copiez le dossier `FeedbackSubsystemPlugin` dans le répertoire `Plugins` de votre projet.
2.  Régénérez les fichiers du projet (Generate Visual Studio Project Files).
3.  Activez le plugin dans **Edit -> Plugins**.
4.  Redémarrez l'éditeur.

### Prérequis
*   Unreal Engine 5.x
*   Niagara Plugin (Activé par défaut)
