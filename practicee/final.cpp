#define SIZE 11

int table[SIZE];

int h2(int k){
    return k-(k%5);
}

int h1(int k){
    return k%SIZE;
}

void init() {
    for(int i = 0; i < SIZE; i++)
        table[i] = -1;
}

void insert(int key){
    int index1 = h1(key);
    int index2 = h2(key);

    for(int i=0; i<SIZE; i++){
      int newin = (index1 + i*index2)%SIZE;

      if(table[newin] == -1){
        table[newin] = key;
        return;
      }
    }
}