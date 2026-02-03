# Projet Multithread Resource Manager

## Infos
- Durée : 2 semaine (environ 30–35 heures)
- Projet en groupe de 2
- Langage : C++
- Application graphique OpenGL
- Plateforme : Windows

## Sujet
Ce projet consiste à développer une architecture multithreadée permettant de charger et de gérer des ressources en parallèle dans une application graphique.

Les ressources (Mesh, Texture, Shader) sont chargées de manière asynchrone via un système de jobs, afin d’éviter de bloquer le thread principal et de permettre une meilleure exploitation des cœurs du processeur.

## Objectifs du projet
- Découvrir et approfondir le multithreading en C++
- Mettre en place un Thread Pool avec plusieurs threads workers
- Gérer une file de jobs partagée entre les threads
- Résoudre les problématiques d’accès concurrent aux données
- Éviter les problèmes classiques :
  - deadlocks
  - data races
- Concevoir une architecture claire, stable et extensible

## Architecture générale
L’architecture repose sur les éléments suivants :
- Un ResourceManager central
- Un ThreadPool contenant plusieurs thread workers
- Une JobQueue partagée
- Des jobs représentant le chargement des ressources

Le ResourceManager est responsable de la création et de la gestion des ressources, ainsi que de l’envoi des tâches de chargement au ThreadPool.

## Fonctionnement
- Une ressource (Mesh, Texture ou Shader) est demandée au ResourceManager
- Le ResourceManager crée un job de chargement associé à cette ressource
- Le job est ajouté à la JobQueue
- Les thread workers du ThreadPool récupèrent les jobs disponibles
- Un thread worker passe de l’état "standby" à "working" lorsqu’il récupère un job
- Le thread exécute le chargement de la ressource
- Une fois le travail terminé, le thread redevient disponible et attend un nouveau job

Les threads qui n’ont pas de travail restent en attente afin d’éviter toute consommation inutile de ressources CPU.

## Contrôles
- Z / Q / S / D : déplacer la caméra
- A : faire tourner la caméra vers la gauche
- E : faire tourner la caméra vers la droite
- R : relancer le programme / recharger la scène
- T : basculer entre le mode mono-thread et multi-thread

Attention :  
Le changement entre mono-thread et multi-thread via la touche **T** ne prend effet **qu’après un rechargement**.  
Il est donc nécessaire d’appuyer sur **T avant d’appuyer sur R** afin d’observer le changement de comportement.

## Gestion des ressources
- Chaque type de ressource (Mesh, Texture, Shader) ajoute ses propres jobs dans la JobQueue
- Les ressources chargées sont conservées par le ResourceManager
- Une ressource déjà chargée n’est pas rechargée une seconde fois
- L’architecture permet d’ajouter facilement de nouveaux types de ressources sans modifier le système de threading

![Architecture diagram](doc/DiagrammeOpenGLMultithread.drawio.svg)
## Synchronisation
- L’accès à la JobQueue est protégé pour éviter les accès concurrents non sécurisés
- Les threads utilisent des mécanismes de synchronisation pour attendre lorsqu’aucun job n’est disponible
- Le système garantit qu’aucun thread ne reste bloqué indéfiniment

## Affichage
L’application affiche une scène graphique utilisant les ressources chargées en multithread.

Il est possible de :
- Lancer le chargement des ressources
- Observer les threads en état de travail ou d’attente
- Comparer le comportement du programme en mono-thread et en multi-thread

Bon review ;)
