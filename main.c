#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

void Wariant_A(unsigned char arg);
void Wariant_B(unsigned char arg);


int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Uzycie: %s <liczba 0-255 lub 0x00-0xFF>\n", argv[0]);
        return 1;
    }


    char *endptr = NULL;
    errno = 0;
    long val = strtol(argv[1], &endptr, 0);


    if (errno == ERANGE || endptr == argv[1] || *endptr != '\0' || val < 0 || val > 255) {
        printf("Blad: '%s' nie jest poprawna liczba z zakresu 0..255 (0x00..0xFF).\n", argv[1]);
        return 1;
    }

    unsigned char arg = (unsigned char)val;
    Wariant_A(arg);
    Wariant_B(arg);

    return 0;
}



void Wariant_A(unsigned char arg)
{
   unsigned char wejscie = arg, wynik = 0;
    __asm{
        mov al, wejscie		
		
		mov bl, al					
		shr bl, 4    		
		xor al, bl			
		
		mov bl, al			
		shr bl, 2			
		xor al, bl			
		
		mov bl, al			
		shr bl, 1			 
		xor al, bl			
		
		xor al, 1;			
		and al, 1;			
		mov wynik, al		
		
		
    }
    printf("Wariant A - dla wejscie == %x wynik wynik= %x\n", wejscie,wynik);

}

void Wariant_B(unsigned char arg)
{
    unsigned char wejscie = arg, wynik = 0;
    __asm{
		mov al, wejscie          
		mov bl, 1        

	petla:
		mov cl, al     	 
		and cl, 1        
		xor bl, cl     	 
		shr al, 1        
		jnz petla      

	mov wynik, bl          
    }
    printf("Wariant B - dla wejscie == %x wynik wynik= %x\n", wejscie,wynik);
}