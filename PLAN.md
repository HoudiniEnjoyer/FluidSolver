# Plan de développement : solveur de fluide eulérien 2D

But : une fenêtre qui s'ouvre en une commande, où l'on injecte de la fumée à la souris et où on la voit tourbillonner
en temps réel, calculée sur le GPU avec OpenCL.

Ce plan dit **quoi** construire, **dans quel ordre** et **comment vérifier**. Il ne donne pas le code.

## 1. Choix de départ

### Eulérien ou SPH ?

« SPH eulérien » mélange deux familles de méthodes :

| | Eulérien (grille) | SPH |
|---|---|---|
| On suit | des cases fixes, le fluide les traverse | des particules qui se déplacent avec le fluide (lagrangien) |
| Structure de données | tableaux 2D | liste de particules + recherche de voisins |
| Point fort | fumée, tourbillons, incompressibilité | éclaboussures, surface libre |
| Sur GPU | direct : une case = un work-item | plus dur : tri et voisins à chaque pas |

**Ce plan suit la méthode sur grille**, comme le `README.md` et `0Learning.md`. Une SPH à particules fixes, dite
« eulérienne », existe [en recherche](https://arxiv.org/abs/2309.01596), mais ce n'est pas un bon premier solveur.
La SPH classique ferait un bon second projet (voir la section 5).

### Stack

| Besoin | Choix | Pourquoi |
|---|---|---|
| Compilateur | G++ (MSYS2 **UCRT64**), C++17 | voir l'encadré ci-dessous |
| Build | CMake + Ninja | déjà installés dans MINGW64, à reprendre dans UCRT64 |
| Calcul GPU | OpenCL, avec les bindings C++ `opencl.hpp` | ils libèrent les ressources tout seuls (RAII) |
| Affichage | raylib | une fenêtre et une texture en quelques lignes, souris et clavier inclus |

> **MINGW64 ou UCRT64 ?** Ton G++ actuel vient de l'environnement MINGW64. Dans l'index de paquets de ta machine
> (21/12/2026), ni raylib ni `opencl-clhpp` n'y sont disponibles, alors qu'ils le sont dans UCRT64.
> Il faut installer toute la chaîne dans UCRT64 et ne pas mélanger les deux.
> Explications : [environnements MSYS2](https://www.msys2.org/docs/environments/).

### Ta machine

- GPU intégré AMD (Ryzen 7 4700U) : 7 compute units, work-group de 256 au maximum, OpenCL C 2.0.
- Il partage la mémoire du CPU : relire l'image côté CPU à chaque frame coûte peu. On commence donc ainsi.
- Cible raisonnable : 128×128 sur CPU, puis 512×512 à 60 images/s sur GPU. C'est une estimation, à mesurer en phase 6.

## 2. Où tu en es

D'après `CppLearning` :

- **Acquis** : boucles, fonctions, `std::vector`, références, `const&`, pointeurs, `struct`, classes, constructeurs.
- **À apprendre en route** : séparation `.h` / `.cpp`, CMake, méthodes `const`, destructeurs et RAII, débogueur, OpenCL.
- **À revoir** : dans `04_memory/dynamic_memory.cpp`, `*pNum` est lu après `delete`. Pourquoi est-ce un problème, même si
  le programme semble marcher ? (Cherche « undefined behavior » et « dangling pointer ».)

Tu n'as pas besoin de l'héritage, des templates avancés ni de `new` / `delete` ici : `std::vector` suffit.

## 3. Architecture visée

```
FluidSim/
├── CMakeLists.txt
├── src/
│   ├── main.cpp          boucle : entrées → step(dt) → affichage
│   ├── Grid.h/.cpp       un champ 2D stocké dans un std::vector<float> 1D
│   ├── SolverCPU.h/.cpp  version de référence
│   ├── SolverGPU.h/.cpp  version OpenCL
│   └── Renderer.h/.cpp   champ → couleurs → texture raylib
└── kernels/
    └── fluid.cl
```

Crée ces fichiers au fur et à mesure, pas tous au début. Trois principes :

- **Le solveur ne connaît pas raylib, et le renderer ne connaît pas OpenCL.** On peut ainsi remplacer l'un sans l'autre.
- **Garder la version CPU.** C'est elle qui dira si la version GPU est juste.
- **Un commit par jalon validé.**

## 4. Les phases

Chaque phase finit par quelque chose de visible. Ne passe à la suivante que quand le jalon est atteint.

### Phase 0 : une fenêtre qui s'ouvre

**Notions** : compilation et édition de liens, headers, CMake (`add_executable`, `find_package`, `target_link_libraries`).

- [ ] Installer la chaîne UCRT64, depuis un terminal MSYS2 :
  ```
  pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,gdb,raylib,opencl-headers,opencl-clhpp,opencl-icd}
  ```
- [ ] Dans le `PATH` Windows, remplacer `C:\msys64\mingw64\bin` par `C:\msys64\ucrt64\bin`. Vérifier avec `where.exe g++`.
- [ ] Ajouter un `.gitignore` qui exclut `build/`.
- [ ] Compiler un « hello world » avec CMake, puis lui ajouter une fonction dans un second fichier `.cpp`.
- [ ] Lier raylib et ouvrir une fenêtre vide.
- [ ] Configurer VS Code (extension CMake Tools) pour compiler et lancer avec un seul raccourci.

**Jalon** : une touche, et la fenêtre s'ouvre.

**Pièges**
- Ouvre le dossier `FluidSim` dans VS Code, pas `Git` : ce dernier a un réglage CMake qui pointe vers `warp`.
- Si CMake garde l'ancien compilateur, c'est son cache : supprime le dossier `build/`.
- Avec Ninja, choisis explicitement `Debug` ou `Release`. Sans optimisation, la simulation CPU sera très lente.

**Ressources** : learncpp [2.8 plusieurs fichiers](https://www.learncpp.com/cpp-tutorial/programs-with-multiple-code-files/)
et [2.11 headers](https://www.learncpp.com/cpp-tutorial/header-files/) ·
[tutoriel CMake](https://cmake.org/cmake/help/latest/guide/tutorial/index.html) (le début suffit) ·
[raylib avec CMake](https://github.com/raysan5/raylib/tree/master/projects/CMake)

### Phase 1 : afficher un champ

L'affichage vient avant la physique : tu pourras ensuite *voir* tes bugs.

**Notions** : classe en `.h` / `.cpp`, liste d'initialisation, méthodes `const`, indice 1D `i + j*nx`.

- [ ] Classe `Grid` : dimensions, données, accès à la case (i, j).
- [ ] La remplir avec un motif connu, par exemple un dégradé horizontal.
- [ ] Convertir chaque valeur en couleur RGBA et l'envoyer dans une texture étirée à la taille de la fenêtre.
- [ ] Ajouter une colormap (noir → violet → orange → blanc, par exemple).
- [ ] Peindre dans la grille à la souris et afficher les FPS.

**Jalon** : tu dessines à la souris dans une grille colorée.

**Pièges**
- Crée la texture **une fois**, puis mets-la à jour à chaque frame. La recréer à chaque frame fait fuir la mémoire.
- L'axe y de l'écran pointe vers le bas. Choisis une convention pour la grille et note-la.
- Une texture raylib ne peut être créée qu'après l'ouverture de la fenêtre.

**Ressources** : [exemple raylib `textures_raw_data`](https://github.com/raysan5/raylib/blob/master/examples/textures/textures_raw_data.c) ·
[cheatsheet raylib](https://www.raylib.com/cheatsheet/cheatsheet.html) (cherche `UpdateTexture`) ·
learncpp [listes d'initialisation](https://www.learncpp.com/cpp-tutorial/constructor-member-initializer-lists/) et
[méthodes const](https://www.learncpp.com/cpp-tutorial/const-class-objects-and-const-member-functions/) ·
[colormaps lisibles](https://colorcet.com/)

### Phase 2 : diffusion de la chaleur (CPU)

C'est l'exercice `heat.cpp` de ta liste, avec un affichage en direct.

**Notions** : stencil (une case dépend de ses 4 voisines), double buffer, `std::swap`, stabilité numérique.

- [ ] Écrire sur papier le laplacien discret à 5 points.
- [ ] Lire dans un buffer, écrire dans l'autre, échanger.
- [ ] Choisir les conditions aux bords : valeur fixée, ou flux nul.
- [ ] Augmenter `dt` jusqu'à l'explosion, et comparer à la limite théorique `dt ≤ h² / (4ν)`.

**Jalon** : une tache peinte à la souris s'étale en douceur.

**Vérification** : avec des bords à flux nul, la somme de toutes les cases reste constante (aux arrondis près).

**Question** : que se passe-t-il si tu lis et écris dans le même buffer ?

### Phase 3 : advection (CPU)

Le fluide transporte la fumée. Ici la vitesse est **imposée**, pas encore calculée.

**Notions** : méthode semi-lagrangienne, interpolation bilinéaire, champ de vecteurs.

- [ ] Fonction d'interpolation bilinéaire, testée seule sur des valeurs calculées à la main.
- [ ] Pour chaque case : remonter la vitesse en arrière, et lire la valeur à l'endroit d'où vient le fluide.
- [ ] Imposer un champ de vitesse en rotation et y placer une tache de fumée.
- [ ] Gérer les positions de départ qui sortent de la grille.

**Jalon** : la tache tourne autour du centre sans exploser, même avec un grand `dt`.

**Vérification** : après un tour complet, la tache revient à sa place, mais plus floue. Ce flou est la *diffusion
numérique*, un défaut connu de la méthode. On le réduit en phase 7.

**Question** : pourquoi remonter en arrière plutôt que de pousser chaque case vers l'avant ?

**Ressources** : [Stam, Real-Time Fluid Dynamics for Games](https://www.dgp.toronto.edu/public_user/stam/reality/Research/pdf/GDC03.pdf),
court et concret · [Jamie Wong, WebGL Fluid Simulation](https://jamie-wong.com/2016/08/05/webgl-fluid-simulation/), très visuel

### Phase 4 : incompressibilité, le solveur complet (CPU)

La phase la plus difficile sur le plan des idées. Prends ton temps.

**Notions** : divergence, gradient, pression, grille décalée (MAC), solveur itératif.

- [ ] Placer `u` et `v` sur les **faces** des cases, la pression et la fumée au **centre**. Fais un dessin avec les indices.
- [ ] Calculer et **afficher** la divergence.
- [ ] Résoudre la pression avec Gauss-Seidel (plus simple), puis avec **Jacobi** (nécessaire pour le GPU).
- [ ] Soustraire le gradient de pression à la vitesse. C'est la *projection*.
- [ ] Faire transporter la vitesse par elle-même.
- [ ] Ajouter les murs, la force à la souris, puis un obstacle circulaire.

Ordre d'un pas : **forces → projection → advection de la vitesse et de la fumée**. L'advection doit utiliser un
champ sans divergence, donc elle vient juste après la projection.

**Jalon** : tu souffles sur la fumée avec la souris et des tourbillons apparaissent.

**Vérification** : affiche la divergence maximale avant et après la projection. Elle doit chuter, et chuter plus quand
tu ajoutes des itérations.

**Pièges**
- Sur la grille décalée, `u` compte (nx+1)×ny valeurs, et `v` nx×(ny+1). Beaucoup d'erreurs viennent de là.
- La vitesse et la fumée ne sont pas aux mêmes positions : attention au décalage d'une demi-case dans l'interpolation.
- Un signe ou un facteur `h`, `dt` oublié dans la pression fait exploser la simulation. Vérifie les unités sur papier.

**Question** : pourquoi Gauss-Seidel est-il difficile à paralléliser, et pas Jacobi ?

**Ressources** (dans cet ordre)
1. Ten Minute Physics n°17 : [vidéo](https://www.youtube.com/watch?v=iKAVRgIrUOU),
   [PDF](https://matthias-research.github.io/pages/tenMinutePhysics/17-fluidSim.pdf),
   [démo](https://matthias-research.github.io/pages/tenMinutePhysics/17-fluidSim.html).
   Regarde le code de la démo après avoir essayé.
2. [Notes de Bridson et Müller-Fischer](https://www.cs.ubc.ca/~rbridson/fluidsimulation/fluids_notes.pdf) : la théorie.
3. « Divergence and curl » de 3Blue1Brown, pour l'intuition.

### Phase 5 : premiers pas en OpenCL

À faire dans un petit exécutable à part, sans toucher au solveur.

**Notions** : platform, device, context, queue, program, kernel, buffer, NDRange, exceptions C++.

- [ ] Afficher le nom de ton GPU.
- [ ] Additionner deux tableaux sur le GPU et vérifier le résultat sur CPU.
- [ ] Charger le kernel depuis un fichier `.cl`, et **afficher le log de compilation** en cas d'erreur.
- [ ] Porter la diffusion de la phase 2 et comparer au CPU.

**Jalon** : la diffusion sur GPU donne le même résultat que sur CPU, à une petite tolérance près.

**Pièges**
- Sans le log de compilation des kernels, tu débogues à l'aveugle. Fais-le en premier.
- `opencl.hpp` ne lève des exceptions que si tu le demandes, par une macro à définir avant l'`#include`.
- Les appels sont **asynchrones** : le calcul n'est pas forcément fini quand la fonction rend la main.
- Le programme cherche le `.cl` à partir du dossier d'où il est lancé. CMake peut copier le fichier ou fournir son chemin.
- En OpenCL C, écris `1.0f` et non `1.0` : sinon le calcul passe en double précision, bien plus lente.

**Ressources** : [Hands On OpenCL](https://handsonopencl.github.io/),
[diapos](https://github.com/HandsOnOpenCL/Lecture-Slides/releases) et
[exercices en C++](https://github.com/HandsOnOpenCL/Exercises-Solutions) ·
[OpenCL Guide de Khronos](https://github.com/KhronosGroup/OpenCL-Guide) ·
[doc des bindings C++](https://github.khronos.org/OpenCL-CLHPP/) ·
[référence OpenCL](https://registry.khronos.org/OpenCL/sdk/3.0/docs/man/html/) ·
learncpp [destructeurs](https://www.learncpp.com/cpp-tutorial/introduction-to-destructors/) et
[exceptions](https://www.learncpp.com/cpp-tutorial/basic-exception-handling/)

### Phase 6 : le solveur sur GPU

- [ ] Porter **un kernel à la fois**, en comparant chaque sortie au CPU : divergence, Jacobi, gradient, advection, forces.
- [ ] Garder tous les champs sur le GPU. Seule l'image à afficher revient vers le CPU, une fois par frame.
- [ ] Pour Jacobi, échanger les deux buffers de pression à chaque itération.
- [ ] Ajouter une touche pour basculer entre CPU et GPU.
- [ ] Mesurer le temps de chaque kernel avec le profiling OpenCL, puis monter en résolution.

**Jalon** : 512×512, fluide à l'œil, contrôlé à la souris.

**Vérification** : compare CPU et GPU après **un seul** pas. Après beaucoup de pas, les petits écarts d'arrondi
grandissent et les images divergent, même si le code est juste. Compare à nombre d'itérations de Jacobi égal.

**Question** : quel kernel domine le temps de calcul ? Le devinais-tu avant de mesurer ?

**Ressources** : [GPU Gems, chapitre 38](https://developer.nvidia.com/gpugems/gpugems/part-vi-beyond-triangles/chapter-38-fast-fluid-dynamics-simulation-gpu).
Le code vise d'anciens shaders et la grille n'est pas décalée, mais le découpage en étapes est le même.

### Phase 7 : beau et rapide

À la carte, selon tes envies :

- [ ] **Vues** : fumée, vitesse, pression, divergence, vorticité, une touche pour chacune. Très utile aussi pour déboguer.
- [ ] **Fumée colorée** : trois champs (R, G, B) transportés ensemble.
- [ ] **Flottabilité** : la fumée chaude monte.
- [ ] **Vorticity confinement** : ravive les petits tourbillons (GPU Gems, chapitre 38).
- [ ] **Advection MacCormack** : beaucoup moins de flou.
- [ ] **Meilleur solveur de pression** : red-black Gauss-Seidel avec sur-relaxation, puis multigrille.
- [ ] **Colormap dans un shader** : envoyer les valeurs brutes et colorer au moment de l'affichage.
- [ ] **Partage OpenCL / OpenGL** : l'image ne quitte plus le GPU. Ta carte le permet (`cl_khr_gl_sharing`), mais c'est
  délicat, et le gain peut être faible avec une mémoire partagée. Mesure d'abord le coût de la relecture.

> Pour le partage OpenGL, il faut `windows.h`, dont certains noms entrent en conflit avec raylib. Isole-le dans un
> `.cpp` qui n'inclut pas `raylib.h`.

## 5. Plus tard

- **3D** : les mêmes équations, mais 128³ représente déjà 8 fois plus de cases que 512². Le rendu volumique devient un sujet en soi.
- **Liquides** : surface libre, avec level set ou FLIP (notes de Bridson).
- **SPH** : un second solveur, à particules. Point de départ : [SPH Tutorial](https://sph-tutorial.physics-simulation.org/).

## 6. Quand ça ne marche pas

1. **Réduis** : une grille 8×8, un seul pas, des valeurs affichées dans la console.
2. **Isole** : désactive les étapes une par une jusqu'à trouver la fautive.
3. **Regarde** : affiche la divergence et la pression, pas seulement la fumée.
4. **Cherche les `NaN`** : trouve la première étape qui en produit un.
5. **Vérifie les indices** : en Debug, utilise `.at()` plutôt que `[]`, qui signale les accès hors du tableau.

| Symptôme | Piste |
|---|---|
| Tout devient blanc ou `NaN` | signe ou facteur faux dans la pression, `dt` trop grand en diffusion |
| Motif en damier | pression et vitesse mal placées sur la grille |
| La fumée dérive en diagonale | demi-case oubliée dans l'interpolation |
| La fumée gonfle ou disparaît | projection absente, ou trop peu d'itérations |
| GPU juste au premier pas, faux ensuite | buffers mal échangés |
