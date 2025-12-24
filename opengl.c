#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
   {
      float x, y, z;
      float r, g, b;
   } Vertex;

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow* window);
char* leerShaders(const char* ruta);
unsigned int compilar_shader(GLenum tipo, const char* codigo);
unsigned int crear_programa_shader(const char* ruta_vertex, const char* ruta_fragment);

char* leerShaders(const char* ruta)
{
   FILE* archivo = fopen (ruta, "rb");
   if(archivo == NULL)
   {
      fprintf(stderr, "Error al abrir el archivo '%s'\n ", ruta);
      perror(" ");
      return NULL;
   }
   
   fseek(archivo, 0, SEEK_END);
   long longitud = ftell(archivo);
   fseek(archivo, 0, SEEK_SET);

   char* contenido = malloc(longitud +1);
   fread(contenido, 1, longitud, archivo);
   contenido[longitud] = '\0';

   fclose(archivo);
   return contenido;
}

unsigned int compilar_shader(GLenum tipo, const char* codigo)
{
   unsigned int shader = glCreateShader(tipo);
   glShaderSource(shader, 1, &codigo, NULL);
   glCompileShader(shader);

   int exito;
   char info_log[512];
   glGetShaderiv(shader, GL_COMPILE_STATUS, &exito);
   if (!exito)
   {
      glGetShaderInfoLog(shader, 512, NULL, info_log);
      printf("ERROR de compilacion de shader: \n%s\n", info_log);
      glDeleteShader(shader);
      return 0;
   }

   return shader;
}

unsigned int crear_programa_shader(const char* ruta_vertex, const char* ruta_fragment)
{
   char *codigo_vertex = leerShaders(ruta_vertex);
   char *codigo_fragment = leerShaders(ruta_fragment);
   
   if (!codigo_vertex || !codigo_fragment)
   {
      free(codigo_vertex);
      free(codigo_fragment);
      
      fprintf(stderr, "ERROR: Mientras se crea el programa, leyendo los shaders. \n");
      return 1;
   }

   unsigned int vertex_shader = compilar_shader(GL_VERTEX_SHADER, codigo_vertex);
   unsigned int fragment_shader = compilar_shader(GL_FRAGMENT_SHADER, codigo_fragment);


   unsigned int programa = glCreateProgram();
   if(programa == 0)
   {
      fprintf(stderr, "ERROR: Mientras se crea el programa, El programa no existe!");
      return -1;
   }

   glAttachShader(programa, vertex_shader);
   glAttachShader(programa, fragment_shader);
   glLinkProgram(programa);

   int exito;
   char info_log[512];
   glGetProgramiv(programa, GL_LINK_STATUS, &exito);
   if(!exito)
   {
      glGetProgramInfoLog(programa, 521, NULL, info_log);
      printf("ERROR de enlace de programa: \n%s\n", info_log);
      glDeleteProgram(programa);
      programa = 0;
   }

   glDeleteShader(vertex_shader);
   glDeleteShader(fragment_shader);

   free(codigo_vertex);
   free(codigo_fragment);
   
   return programa;
}


Vertex* crearTriangulo();

Vertex* crearTriangulo()
{
   Vertex* vertices = (Vertex*)malloc(3 * sizeof(Vertex));

   vertices[0] = (Vertex){-0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f};
   vertices[1] = (Vertex){ 0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f};
   vertices[2] = (Vertex){ 0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f};
   
   return vertices;

}

int main()
{
   
   glfwInit();
   
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

   GLFWwindow *window = glfwCreateWindow(800, 600, "김일성 동지", NULL, NULL);
   if (window == NULL)
   {
      fprintf(stderr, "ERROR: En main, creando la ventana.\n");
      glfwTerminate();
      return -1;
   }
   glfwMakeContextCurrent(window);
   if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
   {
      printf("ERROR: Fallo al inicializar GLAD\n");
      return -1;
   }

   glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


   printf("version: %s\n", glGetString(GL_VERSION));
   printf("GPU: %s\n", glGetString(GL_RENDERER));


   unsigned int VBO, VAO;
   glGenVertexArrays(1, &VAO);
   glGenBuffers(1, &VBO);

   glBindVertexArray(VAO);
   glBindBuffer(GL_ARRAY_BUFFER, VBO);
   
   Vertex *vertices = crearTriangulo();

   glBufferData(GL_ARRAY_BUFFER,
                3 * sizeof(Vertex),
                vertices,
                GL_STATIC_DRAW);

   
   glVertexAttribPointer(0,
                         3,
                         GL_FLOAT,
                         GL_FALSE,
                         sizeof(Vertex),
                         (void*)0);
   
   glEnableVertexAttribArray(0);

    glVertexAttribPointer(1,
                          3,
                          GL_FLOAT,
                          GL_FALSE,
                          sizeof(Vertex),
                          (void*)12);
   
   glEnableVertexAttribArray(1);
   
   unsigned int programa_shader = crear_programa_shader(
      "shaders/default.vert",
      "shaders/default.frag"
   );

   if (programa_shader == 0)
   {
      printf("ERROR: No se pudo crear el programa de shaders\n");
      glfwTerminate();
      return -1;
   }

   printf("shaders cargados correctamente!\n");

   while(!glfwWindowShouldClose(window))
   {
      processInput(window);
      
      glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      glUseProgram(programa_shader);

      glBindVertexArray(VAO);
      glDrawArrays(GL_TRIANGLES, 0, 3);
      
      glfwSwapBuffers(window);
      glfwPollEvents();
   }


   glDeleteVertexArrays(1, &VAO);
   glDeleteBuffers(1, &VBO);

   glDeleteProgram(programa_shader);
   
   glfwDestroyWindow(window);
   glfwTerminate();
   
   free(vertices);

   return 0;
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
   glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
   if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
      glfwSetWindowShouldClose(window, 1);

}





