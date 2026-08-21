#include <stdio.h>
#include <stdint.h>

/*
- **Day 13. 고정 크기 메모리 풀 (Memory Pool) 할당기**
    - **입력:** 할당 요청
    - **출력:** 할당된 메모리 블록 주소 (실패 시 NULL)
    - **제약조건:** 런타임에 `malloc` 사용 금지. 미리 잡아둔 큰 배열 안에서 청크를 쪼개 줄 것.
    - **실행결과:**
    
    [Init] Memory Pool Initialized (10 blocks of 32 bytes)
    Allocated: 0x5a6dbc0c9040, 0x5a6dbc0c9060, 0x5a6dbc0c9080
    Used Blocks: 3
    Freeing 0x5a6dbc0c9060...
    Re-allocated: 0x5a6dbc0c9060 (Should be same as old p2)
*/

// 설정: 블록 크기와 개수
#define BLOCK_SIZE  32
#define POOL_SIZE   10

// 메모리 블록 구조체 (Free List 관리를 위한 연결 리스트 노드)
// 할당되지 않았을 때는 다음 빈 블록을 가리키는 포인터로 사용됨
typedef struct Block {
    struct Block* next;
} Block;

// 메모리 풀 컨텍스트
typedef struct {
    // 실제 메모리 공간 (바이트 배열)
    // 정렬(Alignment)을 위해 uint64_t나 align 속성을 사용할 수 있음
    uint8_t memory_area[POOL_SIZE * BLOCK_SIZE]; 
    
    // 현재 사용 가능한 첫 번째 블록을 가리키는 포인터
    Block* free_list;
    
    // 디버깅용: 현재 사용 중인 블록 수
    int used_count;
} MemoryPool;

// 1. 초기화: 모든 메모리를 쪼개서 연결 리스트로 연결
void pool_init(MemoryPool* pool) {
    
    pool->free_list = NULL;
    pool->used_count = 0;

    for(int i = POOL_SIZE - 1; i>=0; i--){
        //배열의 주소를 뒤부터 쪼개서 가져오는데 memory_area[]의 타입은 uint_8이기 떄문에 케스팅 해준다.
        Block *block = (Block*)&pool->memory_area[i*BLOCK_SIZE]; 

        /*
        지금블록이 B2이고 리스트 상태가 free->B3->B4->NULL 라고 할 때  
        B2->B3->B4, free->B3 가되고 free를 다시 B2에 달아줌 
        결과적으로 free->B2->B3->B4 가됨
        */
        block->next = pool->free_list; // 현재블록이 free가 가르키는 블록(다음 블록)을 가르키도록함
        pool->free_list = block; // free가 현재블록을 가르키도록 함
    }

    printf("[Init] Memory Pool Initialized (%d blocks of %d bytes)\n", POOL_SIZE, BLOCK_SIZE);
}

// 2. 할당: Free List의 헤드(Head)를 떼어줌 (Pop)
void* pool_alloc(MemoryPool* pool) {
    // 가드문
    if(pool->free_list == NULL){
        printf("No memory available for allocation.\n");
        return NULL;
    }
    
    
    Block *block = pool->free_list; // 첫번째 블록 가져오기
    pool->free_list = block -> next; // free가 다음블록 가르키게 하기

    pool->used_count++;

    return block;
}

// 3. 해제: 반환된 블록을 Free List의 헤드에 다시 붙임 (Push)
void pool_free(MemoryPool* pool, void* ptr) {
    // 가드문
    if(ptr == NULL) return;

    Block *block = (Block*) ptr; // 사용자가 할당했던 메모리 주소

    // 초기화 때의 로직과 같음
    block->next = pool->free_list;
    pool->free_list = block;
    
    pool->used_count--;
}


MemoryPool my_pool;

// 테스트 코드
int main() {
    pool_init(&my_pool);

    // 3개 할당
    void* p1 = pool_alloc(&my_pool);
    void* p2 = pool_alloc(&my_pool);
    void* p3 = pool_alloc(&my_pool);

    printf("Allocated: %p, %p, %p\n", p1, p2, p3);
    printf("Used Blocks: %d\n", my_pool.used_count);

    // 1개 해제 (p2)
    printf("Freeing %p...\n", p2);
    pool_free(&my_pool, p2); // 이제 p2가 free_list의 head가 됨
    
    // 다시 1개 할당 (p2와 같은 주소가 나와야 함 - LIFO 특성)
    void* p4 = pool_alloc(&my_pool);
    printf("Re-allocated: %p (Should be same as old p2)\n", p4);

    return 0;
}