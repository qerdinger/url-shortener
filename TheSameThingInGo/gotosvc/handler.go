// Package gotosvc is the Go port of the goto lambda.
package gotosvc

import (
	"fmt"
	"io"
	"net/http"
	"strings"
)

// Address is the page fetched by the handler.
const Address = "https://checkip.amazonaws.com"

// Request is a minimal API Gateway proxy request.
type Request struct{}

// Response is a minimal API Gateway proxy response.
type Response struct {
	StatusCode int
	Headers    map[string]string
	Body       string
}

// Handler fetches pages through Client.
type Handler struct {
	Client *http.Client
}

// NewHandler returns a Handler using http.DefaultClient.
func NewHandler() *Handler { return &Handler{Client: http.DefaultClient} }

// HandleRequest answers 200 with the caller location, 500 with "{}" on failure.
func (h *Handler) HandleRequest(_ Request) Response {
	response := Response{Headers: map[string]string{
		"Content-Type":    "application/json",
		"X-Custom-Header": "application/json",
	}}
	contents, err := h.getPageContents(Address)
	if err != nil {
		response.StatusCode = 500
		response.Body = "{}"
		return response
	}
	response.StatusCode = 200
	response.Body = fmt.Sprintf("{ \"message\": \"hello world\", \"location\": \"%s\" }", contents)
	return response
}

func (h *Handler) getPageContents(address string) (string, error) {
	resp, err := h.Client.Get(address)
	if err != nil {
		return "", err
	}
	defer resp.Body.Close()
	data, err := io.ReadAll(resp.Body)
	if err != nil {
		return "", err
	}
	text := strings.ReplaceAll(string(data), "\r\n", "\n")
	return strings.TrimSuffix(text, "\n"), nil
}
