package gotosvc;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;

import java.io.File;
import java.nio.file.Files;

import org.junit.Test;

import com.amazonaws.services.lambda.runtime.events.APIGatewayProxyResponseEvent;

public class AppTest {

  @Test
  public void successfulResponse() throws Exception {
    File f = File.createTempFile("goto", ".txt");
    f.deleteOnExit();
    Files.writeString(f.toPath(), "1.2.3.4");
    APIGatewayProxyResponseEvent result = new App(f.toURI().toURL().toString()).handleRequest(null, null);
    assertEquals(200, result.getStatusCode().intValue());
    assertEquals("application/json", result.getHeaders().get("Content-Type"));
    String content = result.getBody();
    assertTrue(content.contains("\"message\": \"hello world\""));
    assertTrue(content.contains("\"location\": \"1.2.3.4\""));
  }

  @Test
  public void unreachableAddressReturns500() {
    APIGatewayProxyResponseEvent result = new App("file:///nonexistent/goto-missing").handleRequest(null, null);
    assertEquals(500, result.getStatusCode().intValue());
    assertEquals("{}", result.getBody());
  }

  @Test
  public void defaultConstructorUsesDefaultAddress() {
    new App();
    assertEquals("https://checkip.amazonaws.com", App.DEFAULT_ADDRESS);
  }
}
