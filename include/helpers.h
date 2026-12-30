

void SDL_exit(SDL_Window *window, SDL_Renderer *render);
int PointNearVertice(float px, float py, SDL_Vertex *vertices, int num_vertices);
bool PointInVertexPolygon(float px, float py, const SDL_Vertex *vertices, int num_vertices);
void DrawCircle(SDL_Renderer * renderer, int32_t centreX, int32_t centreY, int32_t radius);