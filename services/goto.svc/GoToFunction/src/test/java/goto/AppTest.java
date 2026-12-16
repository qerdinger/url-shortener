package gotosvc;

import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyResponseEvent;
import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertNotNull;
import static org.junit.Assert.assertTrue;
import org.junit.Test;

public class AppTest {
  @Test
  public void successfulResponse() {
    App app = new App() {
      @Override
      String getPageContents(String address) {
        return "1.2.3.4";
      }
    };
    APIGatewayProxyResponseEvent result = app.handleRequest(null, null);
    assertEquals(200, result.getStatusCode().intValue());
    assertEquals("application/json", result.getHeaders().get("Content-Type"));
    String content = result.getBody();
    assertNotNull(content);
    assertTrue(content.contains("\"message\""));
    assertTrue(content.contains("\"hello world\""));
    assertTrue(content.contains("\"location\""));
  }

  @Test
  public void ioFailureReturns500() {
    App app = new App() {
      @Override
      String getPageContents(String address) throws java.io.IOException {
        throw new java.io.IOException("boom");
      }
    };
    APIGatewayProxyResponseEvent result = app.handleRequest(null, null);
    assertEquals(500, result.getStatusCode().intValue());
    assertEquals("{}", result.getBody());
  }

  @Test
  public void getPageContentsReadsFromUrl() throws Exception {
    java.io.File f = java.io.File.createTempFile("goto", ".txt");
    f.deleteOnExit();
    java.nio.file.Files.writeString(f.toPath(), "hello");
    assertEquals("hello", new App().getPageContents(f.toURI().toString()));
  }
}
