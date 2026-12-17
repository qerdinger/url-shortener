FROM public.ecr.aws/lambda/python:3.13

COPY requirements.txt ${LAMBDA_TASK_ROOT}/
RUN pip install --no-cache-dir -r requirements.txt

COPY goto ${LAMBDA_TASK_ROOT}/goto/
# Command can be overwritten by providing a different command in the template directly.
CMD ["goto.app.handler"]
