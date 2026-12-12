from extractor_texto.evaluacion import extraer_evaluacion
print("Coloque las palabras clave de la parte de evaluación del documento para la extracción: ")
check = True
palabras_claves = []
ruta = input("Pegue la ruta exacta del documento por favor: ")
while check == True:
    palabra = input("Escriba la palabra: ")
    palabras_claves.append(palabra)
    confir = input("Quiere agregar otra palabra? Y/N: ")
    if confir == "N":
        check = False
print(extraer_evaluacion(ruta,palabras_claves))