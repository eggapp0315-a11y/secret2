#include <windows.h>
#include <stdio.h>

// 死迴圈函式
DWORD WINAPI cpu_burner(LPVOID lpParam) {
    int thread_num = *(int*)lpParam;
    printf("[Execution thread %d] begins full-scale kernel optimization...\n", thread_num);
    
    while (1) {
        // 純死迴圈，絕對不加 Sleep()，加了就不會 100%
    }
    return 0;
}

int main() {
    SYSTEM_INFO sysInfo;
    // 1. 動態獲取這台 Windows 電腦的邏輯處理器（核心）總數
    GetSystemInfo(&sysInfo);
    int num_cores = sysInfo.dwNumberOfProcessors;
    
    printf("Detected %d logical cores on your machine.\n", num_cores);
    printf("Initiating full-scale stress test. Please monitor Task Manager...\n\n");

    // 建立控制代碼陣列與編號陣列
    HANDLE *threads = (HANDLE*)malloc(sizeof(HANDLE) * num_cores);
    int *thread_ids = (int*)malloc(sizeof(int) * num_cores);

    // 2. 根據核心數，精準建立相同數量的死迴圈執行緒
    for (int i = 0; i < num_cores; i++) {
        thread_ids[i] = i + 1;
        threads[i] = CreateThread(
            NULL, 
            0, 
            cpu_burner, 
            &thread_ids[i], 
            0, 
            NULL
        );
        
        // 選擇性進階（黑科技）：強制提高執行緒優先權，告訴 Windows 這是最緊急的任務
        SetThreadPriority(threads[i], THREAD_PRIORITY_HIGHEST);
    }

    printf("\nAll cores are firing at full power! Press Enter to end the test and close the program.\n");
    getchar(); // 讓主程式卡在這裡，保持背景執行緒繼續轟炸 CPU

    // 3. 清理資源
    for (int i = 0; i < num_cores; i++) {
        TerminateThread(threads[i], 0); // 強制關閉執行緒
        CloseHandle(threads[i]);
    }
    free(threads);
    free(thread_ids);

    printf("Stress test completed.\n");
    return 0;
}
