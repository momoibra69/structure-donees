#include<stdio.h>
#include<string.h>
void envers(char*chaine,int l){
if(l<0)
return;
printf("%c",chaine[l]);
envers(chaine,l-1);
}
 main(){
char chaine[50];
printf("donnez une chaine\n");
scanf("%s",chaine);
envers(chaine,strlen(chaine)-1);
}
