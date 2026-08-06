#include <stdio.h>


void input_num(int *lotto)
{
    int num;
    int a;
    for(int i=0; i<6; i++){
        printf("번호입력: ");
        scanf("%d", &num);
        a=0;
        for(int j = 0; j<i; j++){
            if(num==lotto[j])
            {
                a=1;
                break;
            }
        }
        if(!a){
            lotto[i]=num;
        }
        else{
            printf("같은 번호가 있습니다 \n");
            i--;
        }
    }
}

void print_num(int *lotto)
{
    printf("로또 번호: ");

    for (int i = 0; i < 6; i++)
    {
        printf("%d ", lotto[i]);
    }

    printf("\n");
}

int main(int argc, char const *argv[])
{
    int lotto_num[6];
    
    input_num(lotto_num);
    print_num(lotto_num);

    

    return 0;
}
