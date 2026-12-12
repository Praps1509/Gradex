import pdfplumber #libreria para trabajar con PDFs

def extraer_evaluacion(pdf_path,palabras_clave): #Funcion para extraer la evaluacion de un curso
    fragmentos_utiles = []
    with pdfplumber.open(pdf_path) as pdf:
        for pagina in pdf.pages:
            texto = pagina.extract_text() or ""
            if any(p in texto for p in palabras_clave):
                tablas = pagina.extract_tables()
                if tablas:
                    for tabla in tablas:
                        filas = ["|".join(celda.strip() for celda in fila if celda)
                                for fila in tabla]
                        fragmentos_utiles.append("\n".join(filas))
                else:
                    fragmentos_utiles.append(texto)
    return "\n---\n".join(fragmentos_utiles)