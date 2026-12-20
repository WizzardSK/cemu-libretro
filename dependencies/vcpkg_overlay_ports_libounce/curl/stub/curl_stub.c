/* libcurl for Switch 2 (libounce), which has no sockets: every transfer
 * fails with CURLE_COULDNT_CONNECT; lists and handles still behave so that
 * callers set up and tear down as usual. See ../portfile.cmake. */
#define CURL_DISABLE_TYPECHECK 1
#include <curl/curl.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

CURLcode curl_global_init(long flags) { (void)flags; return CURLE_OK; }
CURLcode curl_global_init_mem(long flags, curl_malloc_callback m, curl_free_callback f,
                              curl_realloc_callback r, curl_strdup_callback s, curl_calloc_callback c)
{
	(void)flags; (void)m; (void)f; (void)r; (void)s; (void)c;
	return CURLE_OK;
}
void curl_global_cleanup(void) {}
void curl_free(void *p) { free(p); }

CURL *curl_easy_init(void) { return calloc(1, 16); }
void curl_easy_cleanup(CURL *h) { free(h); }
void curl_easy_reset(CURL *h) { (void)h; }
CURLcode curl_easy_setopt(CURL *h, CURLoption o, ...) { (void)h; (void)o; return CURLE_OK; }
CURLcode curl_easy_getinfo(CURL *h, CURLINFO i, ...)
{
	va_list ap;
	void *out;
	(void)h; (void)i;
	va_start(ap, i);
	out = va_arg(ap, void *);
	va_end(ap);
	if (out) {
		memset(out, 0, 8); /* long, double, curl_off_t and pointers are 8 bytes */
	}
	return CURLE_OK;
}
CURLcode curl_easy_perform(CURL *h) { (void)h; return CURLE_COULDNT_CONNECT; }
CURLcode curl_easy_pause(CURL *h, int bitmask) { (void)h; (void)bitmask; return CURLE_OK; }
const char *curl_easy_strerror(CURLcode c)
{
	return c == CURLE_OK ? "No error" : "No network on this platform";
}

struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data)
{
	struct curl_slist *item = malloc(sizeof(*item)), *last;
	if (!item) {
		return NULL;
	}
	item->data = strdup(data ? data : "");
	item->next = NULL;
	if (!list) {
		return item;
	}
	for (last = list; last->next; last = last->next) {
	}
	last->next = item;
	return list;
}
void curl_slist_free_all(struct curl_slist *list)
{
	while (list) {
		struct curl_slist *next = list->next;
		free(list->data);
		free(list);
		list = next;
	}
}

CURLFORMcode curl_formadd(struct curl_httppost **first, struct curl_httppost **last, ...)
{
	(void)first; (void)last;
	return CURL_FORMADD_DISABLED;
}
void curl_formfree(struct curl_httppost *form) { (void)form; }

CURLM *curl_multi_init(void) { return calloc(1, 16); }
CURLMcode curl_multi_cleanup(CURLM *m) { free(m); return CURLM_OK; }
CURLMcode curl_multi_add_handle(CURLM *m, CURL *h) { (void)m; (void)h; return CURLM_OK; }
CURLMcode curl_multi_remove_handle(CURLM *m, CURL *h) { (void)m; (void)h; return CURLM_OK; }
CURLMcode curl_multi_setopt(CURLM *m, CURLMoption o, ...) { (void)m; (void)o; return CURLM_OK; }
CURLMcode curl_multi_perform(CURLM *m, int *running)
{
	(void)m;
	if (running) {
		*running = 0;
	}
	return CURLM_OK;
}
CURLMsg *curl_multi_info_read(CURLM *m, int *msgs)
{
	(void)m;
	if (msgs) {
		*msgs = 0;
	}
	return NULL;
}
CURLMcode curl_multi_timeout(CURLM *m, long *timeout)
{
	(void)m;
	if (timeout) {
		*timeout = -1;
	}
	return CURLM_OK;
}
CURLMcode curl_multi_fdset(CURLM *m, fd_set *r, fd_set *w, fd_set *e, int *max_fd)
{
	(void)m; (void)r; (void)w; (void)e;
	if (max_fd) {
		*max_fd = -1;
	}
	return CURLM_OK;
}

CURLSH *curl_share_init(void) { return calloc(1, 16); }
CURLSHcode curl_share_setopt(CURLSH *s, CURLSHoption o, ...) { (void)s; (void)o; return CURLSHE_OK; }
CURLSHcode curl_share_cleanup(CURLSH *s) { free(s); return CURLSHE_OK; }
