package register;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertNotNull;
import static org.junit.Assert.assertTrue;

import org.junit.Test;

import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyRequestEvent;
import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyResponseEvent;

public class AppTest {

  private APIGatewayProxyResponseEvent call(String body) {
    return new App().handleRequest(new APIGatewayProxyRequestEvent().withBody(body), null);
  }

  @Test
  public void validUrlReturns201() {
    APIGatewayProxyResponseEvent result = call("{\"url\":\"https://example.com/path\"}");
    assertEquals(201, result.getStatusCode().intValue());
    assertEquals("application/json", result.getHeaders().get("Content-Type"));
    assertTrue(result.getBody().contains("https://example.com/path"));
  }

  @Test
  public void invalidUrlReturns500() {
    APIGatewayProxyResponseEvent result = call("{\"url\":\"not a url\"}");
    assertEquals(500, result.getStatusCode().intValue());
    assertTrue(result.getBody().startsWith("Error whilst parsing body!"));
  }

  @Test
  public void malformedJsonReturns500() {
    assertEquals(500, call("{oops").getStatusCode().intValue());
  }

  @Test
  public void nullBodyReturns500() {
    APIGatewayProxyResponseEvent result = call(null);
    assertEquals(500, result.getStatusCode().intValue());
    assertNotNull(result.getBody());
  }
}
