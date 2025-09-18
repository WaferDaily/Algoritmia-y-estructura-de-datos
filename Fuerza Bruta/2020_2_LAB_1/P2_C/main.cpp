#include <iostream>
#include <cmath>
using namespace std;
void cargarMochilaBasica(int combinacion,int longitud,int cromosoma[]) {
    for (int i=0;i<longitud;i++) {
        cromosoma[i]=0;
    }
    int j=0;
    while (combinacion>0) {
        cromosoma[j]=combinacion%2;
        combinacion=combinacion/2;
        j++;
    }
}
int main() {
    int cantMaquinas,cantTipos,presupuesto,gananciaMaxima=0,cantSoluciones=1;
    int costo[10],ganancia[10],tipo[10],verificarTipo[3],cromosoma[10];//Es preferible usar arreglos estaticos con el maximo que nos piden.
    cout<<"Ingresa la cantidad de maquinas: "<<endl;
    cin>>cantMaquinas;//8
    cout<<"Ingrese la cantidad de tipos existentes: "<<endl;// no es necesario, solo sirve para evitar usar numeros en crudo y solo existan variables.
    cin>>cantTipos;//3
    cout<<"Ingrese el presupuesto: "<<endl;
    cin>>presupuesto;//250
    cout<<"Ingrese los datos de las maquinas: "<<endl;
    for (int i=0;i<cantMaquinas;i++) {
        cin>>costo[i]>>ganancia[i]>>tipo[i];
    }
    // 40 150 1 20 80 1 100 300 2 100 150 2 50 80 2 10 50 3 50 120 3 50 150 3
    int combinaciones = pow(2,cantMaquinas);
    //Las combinaciones siempre sera la base elevado a la cantidad de espacios del cromosoma.
    //Por ejemplo: si tienes un cromosoma de 5 espacios y quieres que tenga hasta 3 opciones entonces la combinacion seria:
    //combinaciones = pow(4,longitud del cromosoma).
    //siempre la base debe ser +1 del numero de opciones que quieres porque estamos contando desde el 0.
    //Las opciones del cromosoma serian 0,1,2,3.
    //-------------------OBJETIVOS-------------------
    //1.Verificar que tenga el maximo de ganancias.
    //2.Verificar que el costo sea menor o igual que el presupuesto.
    //3.Verificar que la combinacion tengan como minimo 1 de cada tipo de maquina.
    for (int i=0;i<combinaciones;i++) {
        cargarMochilaBasica(i,cantMaquinas,cromosoma);
        for (int k=0;k<cantTipos;k++)verificarTipo[k]=0;
        int gananciaAcumulada=0,costoAcumulado=0,flagTipo=0;
        for (int j=0;j<cantMaquinas;j++) {
            if (cromosoma[j]==1) {
                costoAcumulado = costoAcumulado + costo[j];
                gananciaAcumulada = gananciaAcumulada + ganancia[j];
                verificarTipo[tipo[j]-1]=1;
                //VerificarTipo tiene 3 espacios.0,1 y 2. Si el tipo[j] es 2.
                //Esta se guardara en el segundo espacio. osea en 1. ya que para VerificarTipo el 1 es el tipo de maquina numero 2.
                //verificarTipo[tipo[j]-1] ... Verificar[2-1]=1 ... Verificar[1]=1.
            }
        }
        for (int k=0;k<cantTipos;k++) {
            if (verificarTipo[k]==0) {
                flagTipo=1;//Esta flag la usamos para que verifique si en la combinacion existen los 3 tipos de maquinas.
                break;
            }
        }
        //-------------------IMPORTANTE-------------------
        //1.Cuando te pidan "una de las mejores soluciones" siempre usar > en vez de >= porque solo te pide la primera solucion
        //desde que llego al maximo de ganancia. Si usas >= te dara la ultima solucion con ese maximo de ganancia.//Leer objetivos.
        if (flagTipo==0 and costoAcumulado<=presupuesto and gananciaAcumulada>gananciaMaxima) {
            gananciaMaxima=gananciaAcumulada;//Solo guardamos la variable que necesitamos.
        }
    }
    //-------------------IMPORTANTE-------------------
    //Copiamos y pegamos todo lo que hicimos antes, pero con la nueva condicion.
    for (int i=0;i<combinaciones;i++) {
        cargarMochilaBasica(i,cantMaquinas,cromosoma);
        for (int k=0;k<cantTipos;k++)verificarTipo[k]=0;
        int gananciaAcumulada=0,costoAcumulado=0,flagTipo=0,cantUnos=0;
        for (int j=0;j<cantMaquinas;j++) {
            if (cromosoma[j]==1) {
                costoAcumulado = costoAcumulado + costo[j];
                gananciaAcumulada = gananciaAcumulada + ganancia[j];
                verificarTipo[tipo[j]-1]=1;
            }
        }
        for (int k=0;k<cantTipos;k++) {
            if (verificarTipo[k]==0) {
                flagTipo=1;
                break;
            }
        }
        //-------------------IMPORTANTE-------------------
        //1.La ganancia siempre sera
        if (flagTipo==0 and costoAcumulado<=presupuesto and gananciaAcumulada==gananciaMaxima) {
            //contamos la cantidad de maquinas usadas.
            for (int k=0;k<cantMaquinas;k++)if (cromosoma[k]==1)cantUnos++;
            //-------------------PRESENTACION FINAL-------------------
            cout<<"=======================================SOLUCION #"<<cantSoluciones;
            cout<<"========================================"<<endl;
            cout<<"Maquinas: ";
            for (int j=0;j<cantMaquinas;j++) {
                if (cromosoma[j]==1) {
                    if (cantUnos==1) {
                        cout<<"y "<<j+1<<". ";
                    }else {
                        cout<<j+1<<", ";
                    }
                    cantUnos--;//Lo restamos para cuando nos quede 1 se escriba 'y' en vez de ', '.
                }
            }
            cout<<"Costo de Maquinas "<<costoAcumulado<<" (Millones de $) y una ganancia de "<<gananciaAcumulada<<" (Millones de $)."<<endl;
        }
    }
    return 0;
}