#include <stdio.h>
#include <stdlib.h>
void swap(int *a,int *b){
    if(a==b){
        return;
    }
    int temp=*a;
    *a=*b;
    *b=temp;
}
void bubble(int* li,int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n-i;j++){
            if(li[j]>li[j+1]){
                swap(&li[j],&li[j+1]);
            }
        }
    }
}
void selection(int* li,int n){
    int *temp;
    for(int i=0;i<n;i++){
        temp=&li[i];
        for(int j=i+1;j<n;j++){
            if(*temp>li[j]){
                temp=&li[j];
            }
        }
        swap(&li[i],temp);
    }
}
void insertion(int* li,int n){
    int j;
    int temp;
    for(int i=0;i<n;i++){
        j=i;
        temp=li[i];
        for(j=i;j>0;j--){
            if(li[j-1]<=temp)
                break;
            li[j]=li[j-1];
        }
        li[j]=temp;
    }
}
#define GAP 4
void shell(int* li,int n){
    int gap=GAP;
    int range;
    while(1){
        if(n/gap==0){
        gap=gap/2;
        continue;
        }
        range=n-gap+n%gap;
        for(int i=0;i<range;i++){
            if(li[i]>li[i+gap]){
                swap(&li[i],&li[i+gap]);
            }
        }
        if(gap==1)
        break;
        gap=gap/2;
    }
}

void merge(int* left,int* right,int n){
    int arr[n];
    int ll,rl;
    ll=n/2;
    rl=n/2+n%2;
    int i=0,j=0,k=0;
    while(i<ll&&j<rl){
        if(left[i]<right[j]){
            arr[k]=left[i];
            i++;
        }
        else{
            arr[k]=right[j];
            j++;
        }
        k++;
    }
    while(i<ll){
        arr[k]=left[i];
        i++;
        k++;
    }
    while(j<rl){
        arr[k]=right[j];
        j++;
        k++;
    }
    for(int i=0;i<n;i++){
        left[i]=arr[i];
    }
}
void mergesort(int* li,int n){
    if(n>1){
        int mid=n/2;
        int *left,*right;
        left=&li[0];
        right=&li[mid];
        mergesort(left,n/2);
        mergesort(right,n/2+n%2);
        merge(left,right,n);
    }

}
void quicksort(int *li,int n){
    if(n==1){return;}
    int pivot=n/2;
    int idx=0;
    for(int i=0;i<n;i++){
        if(li[pivot]>li[i]){
        swap(&li[i],&li[idx]); 
        idx++;
        }
    swap(&li[pivot],&li[idx]);
    int *L,*R;
    L=&li[0];R=&li[idx+1];
    quicksort(L,idx);
    quicksort(R,n-idx-1);
    }
}
void heap_insert(int *copy,int end){
    while(end>0){
        if(copy[end/2]>copy[end])
            swap(&copy[end/2],&copy[end]);
        else
            break;
        end=end/2;
    }
};
void heap_pop(int *copy,int n){
    int idx=0;
    while(idx<n-1){
        if(copy[idx]>copy[idx*2+1]||copy[idx]>copy[idx*2+2]){
            if(copy[idx*2+1]>copy[idx*2+2]){
                swap(&copy[idx*2+2],&copy[idx]);
                idx=idx*2+2;
            }
            else{
                swap(&copy[idx*2+1],&copy[idx]);
                idx=idx*2+1;
            }
        }
        else
            break;
    }
}
int heap_copy(int *li,int *copy,int n){
    int j=n-1;
    for(int i=0;i<n;i++){
        li[i]=copy[0];
        copy[0]=copy[j];
        heap_pop(copy,j);
        j--;
    }
}
void heapsort(int *li,int n){
    int arr[n];
    arr[0]=li[0];
    for(int i=1;i<n;i++){
        arr[i]=li[i];
        heap_insert(arr,i);
    }
    heap_copy(li,arr,n);
}
int main(){
    int n;
    scanf("%d",&n);
    int li[n];
    for(int i=0;i<n;i++){
        scanf("%d",&li[i]);
    }
    heapsort(li,n);
    for(int i=0;i<n;i++){
        printf("%d ",li[i]);
    }
    printf("\n");
}