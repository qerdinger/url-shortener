// Package register is the Go port of the register lambda.
package register

import (
	"encoding/json"
	"fmt"

	"thesamethingingo/register/models"
)

// Request is a minimal API Gateway proxy request.
type Request struct {
	Body string
}

// Response is a minimal API Gateway proxy response.
type Response struct {
	StatusCode int
	Headers    map[string]string
	Body       string
}

// HandleRequest parses the body and answers 201 with the URL, 500 on error.
func HandleRequest(input Request) Response {
	response := Response{Headers: map[string]string{
		"Content-Type":    "application/json",
		"X-Custom-Header": "application/json",
	}}

	var req models.UrlCreation
	err := json.Unmarshal([]byte(input.Body), &req)
	var url string
	if err == nil {
		url, err = req.GetUrl()
	}
	if err != nil {
		response.StatusCode = 500
		response.Body = fmt.Sprintf("Error whilst parsing body! err=[%s]", err.Error())
		return response
	}

	response.StatusCode = 201
	response.Body = fmt.Sprintf("{url: {%s}}", url)
	return response
}
