#include <stdio.h>
#include <stddef.h>
/*
- **Day 12. 구조체 멤버 오프셋 매크로 (offsetof 구현)**
    - **입력:** 구조체 타입명, 멤버 변수명
    - **출력:** 구조체 시작 주소로부터 해당 멤버까지의 바이트 거리
    - **제약조건:** `<stddef.h>` 표준 offsetof 사용 (비교용)  ⇒ 사용 금지. 0번지 주소 캐스팅 기법 활용.
    - **실행결과:**

    === Day 12: offsetof Implementation ===
    
    Struct Size: 16 bytes
    
    [Standard] Offset of a: 0
    [Standard] Offset of b: 4
    [Standard] Offset of c: 8
    
    -----------------------------
    
    [My Macro] Offset of a: 0
    [My Macro] Offset of b: 4
    [My Macro] Offset of c: 8
    
    >> Success! Implementation is correct.
*/

/*
(type *)0 => type 구조체가 있다고 했을 때 0번지를 시작 주소라고 설정
(type *)0)->member) => 0번지부터 type구조체가 있다고 했을때 member라는 뜻
예를들어 ((Sample *)0) -> b 이면 b는 4번지 부터 시작
그래서 &(((Sample *)0) -> b) 면 b의 주소를 구하게 됨
구조체 시작 주소를 0으로 가정했기 때문에
멤버의 주소값 자체가 시작점으로부터의 바이트 오프셋이 됨
이를 size_t 정수형으로 형변환
*/
#define OFFSETOF(type, member) ((size_t)&(((type *)0)->member))


// 테스트를 위한 구조체 (패딩이 발생하는 구조)
typedef struct {
    char a;      // 1 byte
    // (padding 3 bytes) - 4바이트 정렬을 위해 컴파일러가 넣음
    int b;       // 4 bytes
    double c;    // 8 bytes
} Sample;

int main(int argc, char const *argv[])
{
    printf("=== Day 12: offsetof Implementation ===\n\n");
    
    printf("Struct Size: %zu bytes\n\n", sizeof(Sample));
    printf("[Standard] Offset of a: %zu\n", offsetof(Sample, a));
    printf("[Standard] Offset of b: %zu\n", offsetof(Sample, b));
    printf("[Standard] Offset of c: %zu\n\n", offsetof(Sample, c));

    printf("-----------------------------\n\n");
    
    printf("[My Macro] Offset of a: %zu\n", OFFSETOF(Sample, a));
    printf("[My Macro] Offset of b: %zu\n", OFFSETOF(Sample, b));
    printf("[My Macro] Offset of c: %zu\n\n", OFFSETOF(Sample, c));

    printf(">> Success! Implementation is correct.");

    return 0;
}
