# Multithread Resource Manager Project

## Information
- Duration: 2 weeks (approximately 30–35 hours)
- Group project (2 students)
- Language: C++
- OpenGL graphical application
- Platform: Windows

## Subject
This project aims to develop a multithreaded architecture to load and manage resources in parallel within a graphical application.

Resources (Mesh, Texture, Shader) are loaded asynchronously using a job-based system in order to avoid blocking the main thread and to better utilize CPU cores.

## Project Objectives
- Discover and deepen multithreading concepts in C++
- Implement a Thread Pool with multiple worker threads
- Manage a shared job queue between threads
- Solve concurrent data access issues
- Avoid common multithreading problems:
  - deadlocks
  - data races
- Design a clear, stable, and extensible architecture

## General Architecture
The architecture is based on the following components:
- A central ResourceManager
- A ThreadPool containing multiple worker threads
- A shared JobQueue
- Jobs representing resource loading tasks

The ResourceManager is responsible for creating and managing resources, as well as dispatching loading tasks to the ThreadPool.

## Workflow
- A resource (Mesh, Texture, or Shader) is requested from the ResourceManager
- The ResourceManager creates a loading job associated with this resource
- The job is pushed into the JobQueue
- Worker threads from the ThreadPool fetch available jobs
- A worker thread switches from the "standby" state to the "working" state when it takes a job
- The thread executes the resource loading task
- Once finished, the thread becomes available again and waits for a new job

Threads with no work remain idle to avoid unnecessary CPU usage.

## Controls
- Z / Q / S / D: move the camera
- A: rotate the camera to the left
- E: rotate the camera to the right
- Mouse wheel up: move the camera upward
- Mouse wheel down: move the camera downward
- R: reload the program / reload the scene
- T: switch between mono-thread and multi-thread modes

Warning:  
Switching between mono-thread and multi-thread modes using the **T** key only takes effect **after reloading**.  
You must press **T before pressing R** to observe the change.

## Resource Management
- Each resource type (Mesh, Texture, Shader) pushes its own jobs into the JobQueue
- Loaded resources are stored and managed by the ResourceManager
- A resource is never loaded more than once
- The architecture allows new resource types to be added easily without modifying the threading system

## Architecture Diagram
![Architecture diagram](doc/DiagrammeOpenGLMultithread.drawio.svg)

## Synchronization
- Access to the JobQueue is protected to prevent unsafe concurrent access
- Threads use synchronization mechanisms to wait when no job is available
- The system guarantees that no thread remains blocked indefinitely

## Rendering
The application displays a graphical scene using resources loaded in multithreaded mode.

It is possible to:
- Trigger resource loading
- Observe threads in working or waiting states
- Compare mono-thread and multi-thread execution behavior

Good review ;)
