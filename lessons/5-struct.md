# 5단계: struct (구조체)

## 1. struct가 뭘까?
**여러 정보를 한 묶음으로 담는 나만의 상자**다.
학생 한 명에게 "이름"과 "점수"가 있다면, 따로따로 변수를 만드는 대신 한 상자에 묶는다.
```
따로따로:   string name;  int score;
묶어서:     Student s;   →  s.name, s.score
```

## 2. 기본 사용법
```cpp
#include <iostream>
#include <string>
using namespace std;

struct Student {        // 1) 상자 설계도 만들기 (main 위에!)
    string name;
    int score;
};                      // ← 끝에 세미콜론 ; 꼭!

int main() {
    Student s;                  // 2) 설계도로 상자 하나 만들기
    cin >> s.name >> s.score;   // 3) 점(.)으로 안의 칸에 접근
    cout << s.name << " " << s.score << "\n";
    return 0;
}
```
입력 `Kim 90` → 출력 `Kim 90`

- `struct Student { ... };` 는 **설계도**일 뿐, 아직 상자가 없다.
- `Student s;` 를 써야 진짜 상자가 생긴다. (`int x;` 와 똑같은 모양)
- 안의 칸은 `s.name`, `s.score` 처럼 **점(.)** 으로 꺼낸다. (string의 `s.size()`와 같은 점)

## 3. struct + vector = 여러 명
코테에서는 거의 항상 **vector에 struct를 여러 개** 담아 쓴다.
```cpp
int N;
cin >> N;
vector<Student> v(N);               // 학생 상자 N개 (크기 지정! 3-05 기억)
for (int i = 0; i < N; i++) {
    cin >> v[i].name >> v[i].score; // i번째 학생의 이름, 점수
}
for (int i = 0; i < N; i++) {
    cout << v[i].name << " " << v[i].score << "\n";
}
```
`v[i].score` 읽는 법: **v의 i번째 상자**에서 → **score 칸**.

## 4. 최고 점수 학생 찾기 (자주 나오는 패턴)
```cpp
int best = 0;                        // 지금까지 1등의 "번호"
for (int i = 1; i < N; i++) {
    if (v[i].score > v[best].score) best = i;
}
cout << v[best].name << "\n";
```
점수만 기억하면 이름을 모른다 → **번호(인덱스)를 기억**하면 이름·점수 둘 다 꺼낼 수 있다.

## 5. 자주 하는 실수
| 실수 | 결과 | 고치기 |
|---|---|---|
| `struct Student { ... }` 끝에 `;` 없음 | 이상한 컴파일 에러 | `};` 로 끝내기 |
| struct를 main **아래**에 씀 | `'Student' was not declared` | main **위**에 쓰기 |
| `Student.score` (설계도 이름에 점) | 컴파일 에러 | 상자 이름 `s.score` |
| `v.score[i]` | 컴파일 에러 | `v[i].score` (번호 먼저, 칸 나중) |
| `vector<Student> v;` 후 `v[i]` | 런타임 에러 | `vector<Student> v(N);` |
| `cout << s;` 통째 출력 | 컴파일 에러 | 칸마다 `s.name << " " << s.score` |

## 6. typedef는 필요 없다 (C와 다른 점)
C에서는 `struct Student s;` 처럼 매번 `struct`를 붙이기 싫어서 `typedef`를 썼다.
```c
typedef struct { char name[20]; int score; } Student;   // C 방식
```
**C++에서는 `struct Student {...};` 만 써도 바로 `Student s;` 가 된다.** typedef 없이 쓰면 된다.
