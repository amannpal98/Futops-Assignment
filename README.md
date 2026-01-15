# Realtime Log Monitoring Service

A Linux-based multi-threaded log processing service developed in C++. This project demonstrates real-world backend service concepts including multithreading, synchronization, file I/O, and containerization.

## 🚀 Features

- **Real-time Monitoring**: Continuously watches `logs/app.log` for new entries.
- **Multithreaded Architecture**: Uses a Producer-Consumer model with dedicated Reader and Processor threads.
- **Thread-Safe Communication**: Implements a custom `BlockingQueue` using `std::mutex` and `std::condition_variable`.
- **Log Categorization**: Automatically categorizes logs by level (`INFO`, `WARNING`, `DEBUG`, `ERROR`).
- **Error Filtering**: Extracts and writes `ERROR` logs to a separate `logs/error.log` file.
- **Live Summaries**: Displays a processing summary to the console every 10 seconds.
- **Graceful Shutdown**: Handles Linux signals (SIGINT) for clean termination.
- **Containerized**: Fully Dockerized for consistent deployment.

## 🏗 Architecture

The application follows a **Producer-Consumer** pattern:

1.  **FileWatcher (Producer)**: Monitors the log file and pushes new lines into a thread-safe queue.
2.  **LogWorker (Consumer)**: Fetches entries from the queue, parses them, updates statistics, and handles error logging.

## 📂 Project Structure
realtime_log_monitor/
├── src/                # Implementation files (.cpp)
├── include/            # Header files (.h)
├── logs/               # Log storage (app.log, error.log)
├── Makefile            # Build configuration
├── Dockerfile          # Container definition
└── README.md           # Documentation


## 🛠 Getting Started

### Prerequisites

- GCC/G++ compiler
- Make
- Docker (optional)

### Compilation
make

### Running Locally
./realtime_logger

### Stopping Gracefully
Press Ctrl+C to send SIGINT signal and gracefully stop the service.

## 🧪 Testing

To test the real-time processing, append logs to the monitored file in another terminal:

echo "[2025-01-10 11:00:00] INFO Service started" >> logs/app.log
echo "[2025-01-10 11:00:05] ERROR Disk failure detected" >> logs/app.log

**Expected Results:**
- Live summary updates in the application console.
- Error entries automatically saved to `logs/error.log`.

## 🐳 Docker Usage

### Build Image
docker build -t realtime_logger .


### Run Container
Mount the local `logs` directory to the container to persist log data:
docker run -v "$(pwd)/logs:/service/logs" realtime_logger

## ⚠️ Error Handling

The service robustly handles:
- Missing or inaccessible log files.
- Invalid log formats (logged to stderr).
- Concurrent access to shared data structures.
- Clean resource cleanup upon exit.

## 🔮 Future Improvements

- Support for multiple consumer threads for high-volume logs.
- Log rotation handling and management.
- TCP/WebSocket streaming for real-time remote monitoring.
- Configuration via environment variables or CLI arguments.
