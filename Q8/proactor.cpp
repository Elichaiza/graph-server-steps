
#include <pthread.h>
#include <unistd.h>
#include <iostream>
#include "proactor.hpp"

void* proactorThreadWrapper(void* param) {
    auto* threadData = static_cast<std::pair<int, proactorFunc>*>(param);
    int socket_fd = threadData->first;
    proactorFunc threadFunction = threadData->second;
    delete threadData; // Clean up dynamically allocated memory
    return threadFunction(socket_fd);
}

pthread_t startProactor(int socket_fd, proactorFunc threadFunction) {
    pthread_t threadId;
    auto* param = new std::pair<int, proactorFunc>(socket_fd, threadFunction);
    if (pthread_create(&threadId, nullptr, proactorThreadWrapper, param) != 0) {
        std::cerr << "Failed to create proactor thread" << std::endl;
        return 0;
    }
    return threadId;
}

// Function to stop the proactor thread
int stopProactor(pthread_t threadId) {
    // Stopping the thread
    if (pthread_cancel(threadId) != 0) {
        std::cerr << "Error stopping proactor thread" << std::endl;
        return -1;
    }
    if (pthread_join(threadId, NULL) != 0) {
        std::cerr << "Error joining proactor thread" << std::endl;
        return -1;
    }
    return 0;
}
