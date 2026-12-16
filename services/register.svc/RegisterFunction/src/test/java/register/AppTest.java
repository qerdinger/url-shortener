package register;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;

import org.junit.Test;

import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyRequestEvent;
import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyResponseEvent;

public class AppTest {

  private APIGatewayProxyResponseEvent call(String body) {
    APIGatewayProxyRequestEvent request = new APIGatewayProxyRequestEvent().withBody(body);
    return new App().handleRequest(request, null);
  }

  @Test
  public void validUrlReturns201() {
    APIGatewayProxyResponseEvent result = call("{\"url\": \"https://example.com/path?q=1\"}");
    assertEquals(201, result.getStatusCode().intValue());
    assertEquals("application/json", result.getHeaders().get("Content-Type"));
    assertTrue(result.getBody().contains("https://example.com/path?q=1"));
  }

  @Test
  public void invalidUrlReturns500() {
    APIGatewayProxyResponseEvent result = call("{\"url\": \"not a url\"}");
    assertEquals(500, result.getStatusCode().intValue());
    assertTrue(result.getBody().contains("Error whilst parsing body"));
  }

  @Test
  public void malformedJsonReturns500() {
    assertEquals(500, call("{not json").getStatusCode().intValue());
  }

  @Test
  public void missingBodyReturns500() {
    assertEquals(500, call(null).getStatusCode().intValue());
  }

  @Test
  public void emptyObjectReturns500() {
    // url is never set, so reading it fails
    assertEquals(500, call("{}").getStatusCode().intValue());
  }
}
