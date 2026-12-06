# Projet Angry Berd

Projet de jeu 3D inspiré d’**Angry Birds**, développé en C++ avec [Raylib](https://www.raylib.com/) et le moteur physique **Cyclone**.

Le joueur règle l’angle et la puissance d’un lanceur afin d’envoyer des projectiles sur une structure composée de blocs et une cage cible.

## Fonctionnalités

- Caméra 3D orbitale contrôlée à la souris.
- Sol vert situé à `y = 0`.
- Projectiles standard et lourds.
- Gravité et simulation physique avec Cyclone.
- Collisions entre les projectiles, les blocs, la cage et le sol.
- Blocs destructibles soumis aux impacts.
- Système de dégâts avec seuil de destruction.
- Gestion des munitions.
- Écran de victoire lorsque la cage est détruite :
  - par un projectile qui la percute avec suffisamment de force ;
  - par un bloc qui tombe sur la cage avec suffisamment de force.
- Écran de défaite lorsque toutes les munitions sont utilisées et que le dernier projectile s’est arrêté.

## Technologies utilisées

- C++20
- Raylib
- Cyclone Physics Engine
- Microsoft Visual Studio 2026
- Projet Visual Studio `.vcxproj`

## Structure du projet

```text
Raylib/
├── angry_berd/              # Jeu principal
│   ├── Game.cpp             # Boucle principale du jeu
│   ├── Menus.cpp/.h         # Menu et états du jeu
│   ├── Launcher.cpp/.h      # Viseur, angle et puissance du tir
│   ├── InputController.cpp/.h
│   ├── camera.cpp/.h        # Caméra 3D orbitale
│   ├── Colision.cpp/.h      # Collisions avec le sol et les objets
│   ├── Projectile.*         # Classe de base des projectiles
│   ├── StandardProjectile.*
│   ├── HeavyProjectile.*
│   ├── Block.*              # Blocs physiques et destructibles
│   ├── CageBlock.h          # Cage cible
│   ├── DamageSystem.h       # Gestion des destructions
│   ├── PhysicsWorld.h       # Monde physique et détection des collisions
│   └── LevelBuilder.h       # Création du niveau
└── Cyclone/                 # Moteur physique référencé par le projet
```

## Prérequis

- Windows 10 ou Windows 11
- Visual Studio 2026 avec la charge de travail **Développement Desktop en C++**
- Raylib installé ou présent dans le dépôt
- Le projet Cyclone disponible dans `Raylib/Cyclone`

## Compilation

1. Cloner le dépôt :

   ```bash
   git clone https://github.com/fertigi00/Projet-angry-berd.git
   cd Projet-angry-berd
   ```

2. Ouvrir la solution ou le projet `Raylib/angry_berd/angry_berd.vcxproj` dans Visual Studio.

3. Sélectionner la configuration souhaitée :

   - `Debug` ou `Release`
   - `x64` de préférence

4. Vérifier les chemins d’inclusion de Raylib dans les propriétés du projet :

   ```text
   Raylib/raylib-quickstart-main/build/external/raylib-master/src
   Raylib/Cyclone
   ```

5. Compiler le projet avec **Générer la solution**.

> Si Visual Studio indique que `raylib.h` est introuvable, corriger le chemin dans **Propriétés du projet > C/C++ > Général > Répertoires Include supplémentaires**.

## Contrôles

| Action | Touche |
|---|---|
| Viser à gauche / droite | `A` / `D` |
| Modifier l’élévation | `W` / `S` |
| Modifier la puissance | `Q` / `E` |
| Tirer | `ESPACE` |
| Choisir un projectile standard | `1` |
| Choisir un projectile lourd | `2` |
| Quitter la partie vers le menu | `ÉCHAP` |
| Valider une option du menu | `ENTRÉE` |
| Tourner la caméra | Maintenir le bouton droit de la souris |
| Zoomer | Molette de la souris |

## Règles de victoire et de défaite

### Victoire

La partie est gagnée lorsque la cage est détruite. Deux situations peuvent provoquer cette destruction :

1. Un projectile percute la cage avec une force suffisante.
2. Un bloc tombe sur la cage avec une force suffisante.

L’écran `VICTOIRE !` est alors affiché.

### Défaite

Le joueur dispose actuellement de **5 munitions** par partie. La défaite est déclenchée lorsque :

1. toutes les munitions ont été utilisées ;
2. le dernier projectile ne se déplace plus.

L’écran `DEFAITE` est alors affiché.

Depuis l’écran de fin, appuyer sur `ENTRÉE` permet de revenir au menu et de recommencer une partie.

## Architecture physique

Les objets physiques utilisent des corps rigides Cyclone :

- les projectiles utilisent des sphères de collision ;
- les blocs utilisent des boîtes de collision ;
- le sol est représenté par un plan horizontal à `y = 0` ;
- la gravité est appliquée aux projectiles et aux blocs dynamiques ;
- `DamageSystem` écoute les collisions et détruit les entités lorsque leur vitesse d’impact dépasse le seuil défini.

## État du projet

Le projet est en cours de développement. Les prochaines améliorations possibles sont notamment :

- corriger et centraliser la configuration des chemins Raylib ;
- supprimer les projectiles définitivement arrêtés ;
- ajouter des effets sonores et visuels aux impacts ;
- ajouter plusieurs niveaux ;
- afficher une trajectoire prédictive complète ;
- ajouter un compteur de dégâts ou de points.

## Licence

Aucune licence spécifique n’est actuellement définie pour ce projet.
