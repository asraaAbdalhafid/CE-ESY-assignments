#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX 20

// تعريف هيكل المخزن الدائري
typedef struct {
    char data[MAX];
    int head; // للقراءة
    int tail; // للكتابة
    int count;
    int size;
} CircularBuffer;

// تهيئة المخزن
void init(CircularBuffer *cb, int size) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
    cb->size = size;
}

// إضافة بيانات (الكتابة)
bool enqueue(CircularBuffer *cb, char value) {
    if (cb->count == cb->size) {
        printf("\n[Overflow] المخزن ممتلئ!");
        return false;
    }
    cb->data[cb->tail] = value;
    cb->tail = (cb->tail + 1) % cb->size; // الحركة الدائرية
    cb->count++;
    return true;
}

// سحب بيانات (القراءة)
bool dequeue(CircularBuffer *cb, char *res) {
    if (cb->count == 0) {
        printf("\n[Underflow] المخزن فارغ!");
        return false;
    }
    *res = cb->data[cb->head];
    cb->head = (cb->head + 1) % cb->size; // الحركة الدائرية
    cb->count--;
    return true;
}

int main() {
    CircularBuffer cb;
    char name[20], result[40];
    int size;

    printf("أدخل اسمك: ");
    scanf("%s", name);
    
    // دمج الاسم مع السلسلة المطلوبة
    strcpy(result, name);
    strcat(result, "CE-ESY");

    printf("الحجم المختار للمخزن: ");
    scanf("%d", &size);
    init(&cb, size);

    // عملية الاختبار: الكتابة في المخزن
    printf("\n--- جاري الكتابة في المخزن ---\n");
    for (int i = 0; i < strlen(result); i++) {
        enqueue(&cb, result[i]);
    }

    // عملية الاختبار: القراءة من المخزن
    printf("\n--- جاري القراءة من المخزن ---\n");
    char c;
    while (cb.count > 0) {
        if (dequeue(&cb, &c)) printf("%c", c);
    }

    // اختبار الـ Underflow بعد الفراغ
    dequeue(&cb, &c);

    return 0;
}
