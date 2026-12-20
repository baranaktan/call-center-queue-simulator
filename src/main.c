
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define MAXFILENAME 256


/*
@brief Kuyruk dugum yapisi. Her dugum bir musteri ID'si ve
       sonraki dugume isaret eden pointer icerir.
*/
struct QueueNode {
    int customerId;
    struct QueueNode *next;
};

/*
@brief FIFO mantigi ile calisan kuyruk yapisi.
       front en ondeki, rear en arkadaki dugumu gosterir.
*/
struct Queue {
    struct QueueNode *front;
    struct QueueNode *rear;
};

/*
@brief Yigin dugum yapisi. Her dugum bir musteri ID'si ve
       sonraki dugume isaret eden pointer icerir.
*/
struct StackNode {
    int customerId;
    struct StackNode *next;
};

/*
@brief LIFO mantigi ile calisan yigin yapisi.
       top en ustteki dugumu gosterir.
*/
struct Stack {
    struct StackNode *top;
};


/*
@brief Yeni bir Queue olusturur ve dinamik bellek ayirir.

@return Olusturulan kuyrugun bellek adresini dondurur. Basarisizsa NULL.
*/
struct Queue* createQueue() {
    struct Queue *q;
    q = (struct Queue *)malloc(sizeof(struct Queue));
    if (q != NULL) {
        q->front = NULL;
        q->rear = NULL;
    }
    return q;
}

/*
@brief Kuyrugun bos olup olmadigini kontrol eder.

@param q Kontrol edilecek kuyruk isaretcisi

@return Bos ise TRUE (1), doluysa FALSE (0)
*/
int isQueueEmpty(struct Queue *q) {
    if (q->front == NULL) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/*
@brief Kuyruga yeni musteri ekler. Yeni dugum kuyrugun sonuna eklenir.

@param q Ekleme yapilacak kuyruk isaretcisi
@param customerId Eklenecek musterinin ID'si
*/
void enqueue(struct Queue *q, int customerId) {
    struct QueueNode *newNode;
    newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));
    if (newNode != NULL) {
        newNode->customerId = customerId;
        newNode->next = NULL;

        if (q->rear == NULL) {
            /* Kuyruk bossa yeni dugum hem front hem rear olur */
            q->front = newNode;
            q->rear = newNode;
        } else {
            /* Doluysa sona eklenir */
            q->rear->next = newNode;
            q->rear = newNode;
        }
    }
}

/*
@brief Kuyruktan en ondeki musteriyi cikarir ve bellegini serbest birakir.

@param q Cikarma yapilacak kuyruk isaretcisi

@return Cikarilan musterinin ID'si. Kuyruk bossa -1 doner.
*/
int dequeue(struct Queue *q) {
    struct QueueNode *tempNode;
    int val;

    val = -1;
    if (!isQueueEmpty(q)) {
        tempNode = q->front;
        val = tempNode->customerId;
        q->front = q->front->next;

        if (q->front == NULL) {
            /* Son eleman cikarildiysa rear da NULL yapilir */
            q->rear = NULL;
        }
        free(tempNode);
    }
    return val;
}

/*
@brief Kuyruktaki tum dugumlerin bellegini serbest birakir.

@param q Temizlenecek kuyruk isaretcisi
*/
void freeQueue(struct Queue *q) {
    struct QueueNode *current;
    struct QueueNode *temp;

    current = q->front;
    /* Bastan sona tum dugumler gezilerek serbest birakilir */
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    q->front = NULL;
    q->rear = NULL;
}


/*
@brief Yeni bir Stack olusturur ve dinamik bellek ayirir.

@return Olusturulan yiginin bellek adresini dondurur. Basarisizsa NULL.
*/
struct Stack* createStack() {
    struct Stack *s;
    s = (struct Stack *)malloc(sizeof(struct Stack));
    if (s != NULL) {
        s->top = NULL;
    }
    return s;
}

/*
@brief Yiginin bos olup olmadigini kontrol eder.

@param s Kontrol edilecek yigin isaretcisi

@return Bos ise TRUE (1), doluysa FALSE (0)
*/
int isStackEmpty(struct Stack *s) {
    if (s->top == NULL) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/*
@brief Yigina yeni musteri ekler. Yeni dugum yiginin tepesine eklenir.

@param s Ekleme yapilacak yigin isaretcisi
@param customerId Eklenecek musterinin ID'si
*/
void pushStack(struct Stack *s, int customerId) {
    struct StackNode *newNode;
    newNode = (struct StackNode *)malloc(sizeof(struct StackNode));
    if (newNode != NULL) {
        newNode->customerId = customerId;
        newNode->next = s->top;
        s->top = newNode;
    }
}

/*
@brief Yigindan en ustteki musteriyi cikarir ve bellegini serbest birakir.

@param s Cikarma yapilacak yigin isaretcisi

@return Cikarilan musterinin ID'si. Yigin bossa -1 doner.
*/
int popStack(struct Stack *s) {
    struct StackNode *tempNode;
    int val;

    val = -1;
    if (!isStackEmpty(s)) {
        tempNode = s->top;
        val = tempNode->customerId;
        s->top = s->top->next;
        free(tempNode);
    }
    return val;
}

/*
@brief Yigindaki tum dugumlerin bellegini serbest birakir.

@param s Temizlenecek yigin isaretcisi
*/
void freeStack(struct Stack *s) {
    struct StackNode *current;
    struct StackNode *temp;

    current = s->top;
    /* Tepeden alta tum dugumler gezilerek serbest birakilir */
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    s->top = NULL;
}


/*
@brief Musait olan en kucuk sicil numarali temsilciyi bulur.
       Temsilci dizisinde -1 degeri o temsilcinin bos oldugunu gosterir.

@param repStatus Temsilci durumlarini tutan dizi (-1 = bos, diger = musteri ID)
@param totalReps Toplam temsilci sayisi

@return Musait en kucuk sicil numarasi, yoksa -1
*/
int findFreeRep(int *repStatus, int totalReps) {
    int i;
    int result;

    result = -1;
    /* Dizide bastan sona tarayarak ilk bos temsilciyi bulur */
    for (i = 0; i < totalReps; i++) {
        /* Henuz bos temsilci bulunmadiysa ve bu temsilci bossa kaydet */
        if (repStatus[i] == -1 && result == -1) {
            result = i;
        }
    }
    return result;
}

/*
@brief Belirli bir musteriyi hangi temsilcinin karsiladigini bulur.

@param repStatus Temsilci durumlarini tutan dizi
@param totalReps Toplam temsilci sayisi
@param customerId Aranan musterinin ID'si

@return Musteriyi karsilayan temsilcinin sicil numarasi, yoksa -1
*/
int findRepByCustomer(int *repStatus, int totalReps, int customerId) {
    int i;
    int result;

    result = -1;
    /* Tum temsilciler taranarak musteri ID'si eslestirilir */
    for (i = 0; i < totalReps; i++) {
        if (repStatus[i] == customerId && result == -1) {
            result = i;
        }
    }
    return result;
}

/*
@brief Bir temsilci bosa ciktiginda, once Stack'ten (aktarma oncelikli),
       sonra Queue'dan (normal bekleme sirasi) musteri atamasi yapar.
       Atama yapilirsa ekrana zaman, musteriID ve temsilci sicil no basilir.

@param currentTime Olayin gerceklestigi guncel zaman
@param repStatus Temsilci durumlarini tutan dizi
@param totalReps Toplam temsilci sayisi
@param transferStack Aktarma bekleme alani
@param waitQueue Normal bekleme sirasi
*/
void tryAssignNext(int currentTime, int *repStatus, int totalReps,
                   struct Stack *transferStack, struct Queue *waitQueue) {
    int freeRep;
    int customerId;

    freeRep = findFreeRep(repStatus, totalReps);

    /* Bos temsilci yoksa atama yapilamaz */
    if (freeRep != -1) {
        if (!isStackEmpty(transferStack)) {
            /* Aktarma alani (Stack) onceliklidir, en son eklenen alinir */
            customerId = popStack(transferStack);
            repStatus[freeRep] = customerId;
            printf("%d %d %d\n", currentTime, customerId, freeRep);
        } else if (!isQueueEmpty(waitQueue)) {
            /* Stack bossa normal bekleme sirasindan (Queue) alinir */
            customerId = dequeue(waitQueue);
            repStatus[freeRep] = customerId;
            printf("%d %d %d\n", currentTime, customerId, freeRep);
        }
    }
}


/*
@brief Cagri merkezi simulasyonunu dosyadan okuyarak calistirir.
       Olaylari sirayla isleyerek musteri-temsilci eslemelerini basar.

@return 0 (basarili cikis), 1 (dosya acilamadi)
*/
int main() {
    char *fileName;               /* Dosya adini tutan dinamik string */
    FILE *inputFile;              /* Girdi dosyasi isaretcisi */
    int totalReps;                /* Temsilci sayisi */
    int totalEvents;              /* Olay sayisi */
    int *repStatus;               /* Temsilci durumlarini tutan dinamik dizi */
    struct Queue *waitQueue;      /* Normal bekleme sirasi */
    struct Stack *transferStack;  /* Aktarma bekleme alani */
    int i;                        /* Dongu indeksi */
    int eventTime;                /* Olayin zamani */
    int eventType;                /* Olay tipi (1=arama, 2=bitis, 3=aktarma) */
    int eventData;                /* Olayin verisi (musteriID veya sicilNo) */
    int freeRep;                  /* Musait temsilci sicil numarasi */
    int repIdx;                   /* Aktarma sirasinda bulunan temsilci indeksi */

    /* Dosya adi icin dinamik bellek ayrilir */
    fileName = (char *)malloc(MAXFILENAME * sizeof(char));

    printf("Lutfen okunacak dosya adini giriniz (orn: input04.txt): ");
    scanf("%s", fileName);

    /* Dosya yolu Relative Path verilmistir */
    inputFile = fopen(fileName, "r");
    if (inputFile == NULL) {
        printf("%s dosyasi bulunamadi.\n", fileName);
        free(fileName);
        return 1;
    }

    fscanf(inputFile, "%d", &totalReps);
    fscanf(inputFile, "%d", &totalEvents);

    /* Temsilci dizisi dinamik olarak olusturulur */
    repStatus = (int *)malloc(totalReps * sizeof(int));
    waitQueue = createQueue();
    transferStack = createStack();

    /* Baslangicta tum temsilciler bos olarak isaretlenir */
    for (i = 0; i < totalReps; i++) {
        repStatus[i] = -1;
    }

    /* Her olay sirayla okunur ve islem tipine gore dallanilir */
    for (i = 0; i < totalEvents; i++) {
        fscanf(inputFile, "%d %d %d", &eventTime, &eventType, &eventData);

        switch (eventType) {
            case 1:
                /* Tip 1: Musteri cagri merkezini ariyor */
                freeRep = findFreeRep(repStatus, totalReps);
                if (freeRep != -1) {
                    /* Musait temsilci varsa dogrudan baglanir */
                    repStatus[freeRep] = eventData;
                    printf("%d %d %d\n", eventTime, eventData, freeRep);
                } else {
                    /* Musait temsilci yoksa normal bekleme sirasina alinir */
                    enqueue(waitQueue, eventData);
                }
                break;

            case 2:
                /* Tip 2: Temsilci gorusmeyi bitirir, eventData = sicil numarasi */
                repStatus[eventData] = -1;
                /* Temsilci bosa ciktiginda bekleyen musteri varsa atanir */
                tryAssignNext(eventTime, repStatus, totalReps, transferStack, waitQueue);
                break;

            case 3:
                /* Tip 3: Musteri aktarma talep ediyor, eventData = musteriID */
                repIdx = findRepByCustomer(repStatus, totalReps, eventData);
                if (repIdx != -1) {
                    /* Temsilci serbest birakilir */
                    repStatus[repIdx] = -1;
                    /* Musteri aktarma yiginina (Stack) eklenir */
                    pushStack(transferStack, eventData);
                    /* Bosa cikan temsilciye bekleyen musteri atanmaya calisilir */
                    tryAssignNext(eventTime, repStatus, totalReps, transferStack, waitQueue);
                }
                break;

            default:
                break;
        }
    }

    fclose(inputFile);

    /* Dinamik bellekler serbest birakilir: once dugumler, sonra struct'lar */
    free(repStatus);
    freeQueue(waitQueue);
    free(waitQueue);
    freeStack(transferStack);
    free(transferStack);
    free(fileName);

    return 0;
}
