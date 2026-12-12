# Contrato Oficial de API — Gradex (`API_CONTRACT.md`)

**Versión:** 1.0  
**Arquitectura:** Microservicios REST detrás de Nginx API Gateway  
**Puertos en Docker (Red interna):**
- **Gateway (Nginx):** `http://localhost:80` (Punto de entrada único para Web, CLI y Daemon C)
- **Core Service (Java / Spring Boot):** `http://core-java:8080` -> Prefijo público `/api/v1`
- **AI & Docs Service (Python / FastAPI):** `http://ai-python:8000` -> Prefijo público `/ai/v1`

---

## Convenciones Generales

1. **Formato de datos:** Todas las peticiones y respuestas (excepto subida de PDFs) usan `Content-Type: application/json` con codificación UTF-8.
2. **Nomenclatura JSON:** `camelCase` en todos los campos (ej. `notaAcumulada`, `fechaLimite`) para mantener compatibilidad nativa entre Java (Jackson) y Python (Pydantic).
3. **Fechas y horas:** Formato estándar **ISO 8601** (`YYYY-MM-DDTHH:mm:ssZ`).
4. **Autenticación:** Todas las rutas bajo `/api/v1/*` (excepto `/auth/*`) requieren cabecera:
   ```http
   Authorization: Bearer <JWT_TOKEN>
