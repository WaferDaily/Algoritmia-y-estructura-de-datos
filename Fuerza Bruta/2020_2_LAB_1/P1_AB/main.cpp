//By: Wafer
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
    int obrerosMAX, obrerosMIN,presupuesto,mejorCombinacion,mejorPresupuesto,cantUnos;
    double roturaMinima=999999;
    int rotura[12],salario[12],cromosoma[12];
    cout<<"Ingrese la cantidad maxima de obreros: "<<endl;
    cin>>obrerosMAX;//7
    cout<<"Ingrese la cantidad minima de obreros: "<<endl;
    cin>>obrerosMIN;//4
    cout<<"Ingrese el presupuesto: "<<endl;
    cin>>presupuesto;//20
    cout<<"Ingrese los datos de los obreros: "<<endl;
    for (int i=0;i<obrerosMAX;i++) {
        cin>>rotura[i]>>salario[i];
    }
    // 1 10 5 5 1 5 10 3 5 2 6 1 2 8
    int combinaciones = pow(2,obrerosMAX);
    //Las combinaciones siempre sera la base elevado a la cantidad de espacios del cromosoma.
    //Por ejemplo: si tienes un cromosoma de 5 espacios y quieres que tenga hasta 3 opciones entonces la combinacion seria:
    //combinaciones = pow(4,longitud del cromosoma).
    //siempre la base debe ser +1 del numero de opciones que quieres porque estamos contando desde el 0.
    //Las opciones del cromosoma serian 0,1,2,3.
    //-------------------OBJETIVOS-------------------
    //1.Verificar que tenga la minima cantidad de obreros.
    //2.Verificar que el salario acumulado no pase del presupuesto.
    //3.Verificar que la rotura promedio sea la menor posible.
    for (int i=0;i<combinaciones;i++) {
        cargarMochilaBasica(i,obrerosMAX,cromosoma);
        //inicializar las variables para que puedan usarse de nuevo en cada combinacion.
        double roturaPromedio=0;//resultado final despues de dividir la rotura acumulada con la cantidad de obreros activo.
        int roturaAcumulada=0;
        int salarioAcumulado=0;
        int cantObrerosActivos=0;
        for (int j=0;j<obrerosMAX;j++) {
            if (cromosoma[j]==1) {
                cantObrerosActivos++;//Tiene doble funcion: servira para sacar el promedio y a la par verificar la cantidad de obreros.
                salarioAcumulado = salarioAcumulado + salario[j];//acumulamos los salarios con su respectivo indice.
                roturaAcumulada = roturaAcumulada + rotura[j];//acumulamos la rotura con su respectivo indice.
            }
        }
        if (cantObrerosActivos>=obrerosMIN) {
            roturaPromedio = (double)roturaAcumulada/cantObrerosActivos;//Usamos (double) para poder tener el resultado en decimales.
            //-------------------IMPORTANTE-------------------
            //1.Cuando te pidan "una de las mejores soluciones" siempre usar > en vez de >= porque solo te pide la primera solucion
            //desde que llego al minimo de rotura. Si usas >= te dara la ultima solucion con ese minimo de rotura.
            if (roturaMinima>roturaPromedio and salarioAcumulado<=presupuesto) {
                roturaMinima=roturaPromedio;
                mejorPresupuesto = salarioAcumulado;
                mejorCombinacion = i;
                cantUnos = cantObrerosActivos;//Esto nos servira para poder darle forma al resultado final.
            }
        }
    }
    //cargarmos con la mejor combinacion guardada.
    cargarMochilaBasica(mejorCombinacion,obrerosMAX,cromosoma);
    //-------------------PRESENTACION FINAL-------------------
    cout<<"Obreros: ";
    for (int i=0;i<obrerosMAX;i++) {
        if (cromosoma[i]==1) {
            if (cantUnos==1) {
                cout<<"y "<<i+1<<". ";
            }else {
                cout<<i+1<<", ";
            }
            cantUnos--;//Lo restamos para cuando nos quede 1 se escriba 'y' en vez de ', '.
        }
    }
    cout<<"Costo de Salarios de "<<mejorPresupuesto<<" (Miles de $) y una rotura promedio de "<<roturaMinima<<'.'<<endl;
    return 0;
}